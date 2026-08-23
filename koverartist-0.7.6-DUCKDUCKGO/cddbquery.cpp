/*
   Copyright (C) 2006-2011 by Stefan Taferner <taferner@kde.org>

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
*/

#include "cddbquery.h"

#include "cddbchooser.h"
#include "log.h"
#include "settings.h"
#include "config.h"

#include <qnetworkaccessmanager.h>
#include <qnetworkreply.h>
#include <qurl.h>
#include <klocale.h>
#include <kmessagebox.h>

#include <qapplication.h>
#include <qdir.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <qtextstream.h>
#include <iostream>

#include <errno.h>
#include <string.h>



#ifdef ENABLE_AUDIOCD

typedef QMap<QString,QString> StringMap;

#define Q_(x) #x
#define Q(x) Q_(x)

CddbQuery::CddbQuery(QWidget *aParent)
:Inherited()
,mParent(aParent)
,mNetworkManager(new QNetworkAccessManager(this))
,mJob(0)
,mDiscInfo(0)
,mDisc()
,mHello()
,mData()
,mCddbIdStr()
,mActive(false)
,mHandlingInexactMatch(false)
{
   // Fill the cddb-hello string
   const char* logName = getenv("LOGNAME");
   if (!logName || !*logName) logName = "anonymous";
   const char* hostName = getenv("HOSTNAME");
   if (!hostName || !*hostName) hostName = "localhost";
   mHello = QString("hello=juergen@koverartist.local+koverartist+0.7.6");
}


CddbQuery::~CddbQuery()
{
   if (mJob)
      mJob->abort();
   delete mDiscInfo;
}


bool CddbQuery::testBusy() const
{
   if (mActive)
   {
      KMessageBox::error(mParent, i18n("A cddb query is already active.\n"
         "Please try again afterwards."), i18n("Error")+" - KoverArtist", 0);
   }
   return mActive;
}


void CddbQuery::cddbQueryAudioCd()
{
   if (testBusy()) return;

   const KoverArtist::Settings* stg = KoverArtist::Settings::instance();
   KoverArtist::Settings::CddbAccess mode = stg->cddbAccess;

   mCddbIdStr = QString::null;
   mDisc.clear();

   mActive = true;
   if (!readCd())
   {
      mActive = false;
      return;
   }

   if (mode & KoverArtist::Settings::CDDB_LOCAL)
   {
      emit status(i18n("Scanning local CDDB files..."));
      qApp->processEvents(QEventLoop::AllEvents, 500);

      if (localCddbLookup())
      {
         emit status(i18n("Found: %1").arg(mDisc.title()));
         emit finished();
         mActive = false;
         return;
      }
      else emit status(i18n("No matching local CDDB files found."));
   }

   if (mode & KoverArtist::Settings::CDDB_REMOTE)
   {
      emit status(i18n("Querying CDDB server %1...")
         .arg(KoverArtist::Settings::instance()->cddbServer));

      QString cddbStr = mDiscInfo->cddbQueryString();
      cddbStr.replace(' ', '+');
      startCddbQuery("cddb+query+"+cddbStr);
   }
   else mActive = false;
}


bool CddbQuery::readCd()
{
   if (mDiscInfo) delete mDiscInfo;
   mDiscInfo = new CdInfo(KoverArtist::Settings::instance()->cdDevice);

   emit status(i18n("Scanning audio-cd..."));
   if (!mDiscInfo->open() || !mDiscInfo->readDisc())
   {
      emit status(mDiscInfo->errorText());
      KMessageBox::error(mParent, mDiscInfo->errorText(), i18n("Error")+" - KoverArtist", 0);
      return false;
   }

   mCddbIdStr.sprintf("%08lx", mDiscInfo->cddbId());
   return true;
}


void CddbQuery::startCddbQuery(const QString& aCmd)
{
   KoverArtist::Settings* stg = KoverArtist::Settings::instance();
   mData = QString::null;

   QString urlString = QString("https://%1:%2/~cddb/cddb.cgi?cmd=%3&%4&proto=3")
      .arg(stg->cddbServer)
      .arg(stg->cddbPort)
      .arg(aCmd)
      .arg(mHello);

   logInfo("CDDB-query string: %1").arg(urlString);

   QUrl url = QUrl::fromEncoded(urlString.toUtf8());

   QNetworkRequest request(url);

   mJob = mNetworkManager->get(request);

   connect(mJob, SIGNAL(readyRead()),
           this, SLOT(cddbDataArrived()));

   connect(mJob, SIGNAL(finished()),
           this, SLOT(cddbResult()));
}


void CddbQuery::cddbDataArrived()
{
   if (!mJob)
      return;

   mData += QString::fromUtf8(mJob->readAll());

   int code = 0;
   int idx = mData.indexOf(' ');
   if (idx > 0)
      code = mData.left(idx).toInt();

   if (code == 211 || code == 210)
   {
      bool terminated =
         mData.endsWith("\r\n.\r\n") ||
         mData.endsWith("\n.\n");

      if (!terminated)
         return;
   }

   /*
    * Das eigentliche CDDB-Protokoll wird weiterhin von
    * cddbDataArrived() verarbeitet.
    *
    * Dieser Slot wird deshalb nach dem Empfang erneut
    * mit dem bereits gesammelten mData ausgewertet.
    */
   QStringList res, lines;
   QString lineSep = (mData.indexOf("\r\n") >= 0) ? "\r\n" : "\n";
   splitString(lines, mData, lineSep);

   QString line0;
   if (lines.length() > 0)
      line0 = lines[0];

   logDebug("CDDB-query reply: %1").arg(line0);

   int idxSpace = mData.indexOf(' ');
   int replyCode = 0;
   if (idxSpace > 0)
      replyCode = mData.left(idxSpace).toInt();

   if (replyCode == 210 || replyCode == 211)
   {
      bool terminated =
         mData.endsWith("\r\n.\r\n") ||
         mData.endsWith("\n.\n");

      if (!terminated)
         return;
   }

   QString str;
   bool done = false;

   switch (replyCode)
   {
   case 200:
      splitString(res, line0, " ", 4);
      if (res.count() >= 4)
      {
         emit status(i18n("Fetching details..."));
         cddbFetchDetails(res[1], res[2], res[3]);
      }
      break;

   case 210:
      splitString(res, line0, " ", 4);
      if (res.count() >= 4)
      {
         emit status(i18n("Found: %1").arg(mDisc.title()));
         storeCddbFile(res[1], res[2], mData);
         parseCddbEntry(lines);
         done = true;
      }
      break;

   case 211:
      if (lines.count() > 2)
      {
         lines.pop_front();
         lines.pop_back();

         if (lines.count() > 1)
         {
            if (mHandlingInexactMatch)
               return;

            mHandlingInexactMatch = true;
            str = handleInexactMatch(lines);
            mHandlingInexactMatch = false;
         }
         else
            str = lines.front();

         if (str.isEmpty())
         {
            done = true;
            break;
         }

         splitString(res, str, " ", 3);

         if (res.count() >= 3)
         {
            emit status(i18n("Fetching details..."));
            cddbFetchDetails(res[0], res[1], res[2]);
         }
      }
      break;

   default:
      if (replyCode != 0)
      {
         emit status(i18n("Unknown CDDB reply: %1").arg(line0));
         done = true;
      }
      break;
   }

   if (done)
   {
      mJob = 0;
      emit finished();
      mActive = false;
      mData = QString::null;
   }
}


void CddbQuery::cddbResult()
{
   QNetworkReply *reply =
      qobject_cast<QNetworkReply *>(sender());

   if (!reply)
      return;

   logDebug("CDDB-query job ended");

   if (reply->error() != QNetworkReply::NoError)
   {
      KMessageBox::error(
         mParent,
         reply->errorString(),
         i18n("Error")+" - KoverArtist",
         0);
   }

   mData += QString::fromUtf8(reply->readAll());

   // Ignore the finished() signal of an older query if a
   // newer CDDB request has already replaced mJob.
   if (reply != mJob)
   {
      reply->deleteLater();
      return;
   }

   if (!mData.isEmpty() &&
       !mData.endsWith("\r\n.\r\n") &&
       !mData.endsWith("\n.\n"))
   {
      KMessageBox::error(
         mParent,
         mData,
         i18n("Error")+" - KoverArtist");
   }

   // Process the final bytes of the current reply.
   if (!mData.isEmpty())
      cddbDataArrived();

   if (mJob == reply)
   {
      reply->deleteLater();
      mJob = 0;

      if (mActive)
      {
         emit finished();
         mActive = false;
      }
   }
}


QString CddbQuery::handleInexactMatch(const QStringList& aLines) const
{
   logDebug("%%%% handleInexactMatch");
   CddbChooser dlg(aLines, i18n("Multiple Matches Found"),
                   i18n("Multiple database entries match.\nPlease select the right one."),
                   mParent);

   if (dlg.exec()!=QDialog::Accepted) return QString::null;
   return dlg.currentItem();
}


void CddbQuery::cddbFetchDetails(const QString& aGenre, const QString& aCddbId,
                                 const QString& aTitle)
{
   mDisc.clear();
   mDisc.setTitle(aTitle);
   startCddbQuery("cddb+read+" + aGenre + "+" + aCddbId);
}


void CddbQuery::parseCddbEntry(const QStringList& aLines)
{
   QStringList::const_iterator it;
   QString k;
   int idx, i;

   mDisc.clear();

   QStringList& entries = mDisc.entries();
   for (it=aLines.begin(), i=1; it!=aLines.end(); ++it)
   {
      const QString& line = *it;
      idx = line.indexOf('=');
      if (idx>0)
      {
         k = line.left(6);
         if (k=="TTITLE")
         {
            k.sprintf("%2d. ", i++);
            entries.push_back(k + line.mid(idx+1));
            std::cerr << "### CDDB TRACK = ["
                      << (k + line.mid(idx+1)).toStdString()
                      << "] ###" << std::endl;
         }
         else if (k=="DTITLE") mDisc.setTitle(QString::fromUtf8(line.mid(idx+1).toLatin1()));
      }
   }
}


void CddbQuery::splitString(QStringList& aResult, const QString& aStr,
                            const QString& aSep, int aElems) const
{
   int beg, end, cnt, len=aStr.length();
   int sepLen=aSep.length();

   aResult.clear();
   for (beg=0,cnt=1,end=-1; (aElems<0||cnt<aElems)&&beg<len; beg=end+sepLen, ++cnt)
   {
      end = aStr.indexOf(aSep, beg);
      if (end<0) end = len;
      if (end>=0 && end-beg>0)
         aResult.push_back(aStr.mid(beg, end-beg));
   }

   if (beg<len)
      aResult.push_back(aStr.mid(beg));
}


bool CddbQuery::canDecode(const KUrl& aUrl)
{
   QChar ch;
   int i;

   // Test if the url could be a cddb entry
   QString fname = aUrl.fileName();
   for (i=fname.length()-1; i>=0; --i)
   {
      ch = fname[i].toLower();
      if (!ch.isDigit() && (ch<'a' || ch>'f')) break;
   }
   if (i<0) return true;

   // Test if the url could be a cddb result page
   if (aUrl.queryItem("cat").isEmpty() || aUrl.queryItem("id").isEmpty())
      return false;

   return true;
}


bool CddbQuery::fromUrl(const KUrl& aUrl)
{
   if (testBusy()) return false;

   QString cat = aUrl.queryItem("cat");
   QString id = aUrl.queryItem("id");
   bool ok = true;

   if (!cat.isEmpty() && !id.isEmpty())
   {
      mActive = true;
      cddbFetchDetails(cat, id, QString::null);
   }
   else
   {
      QString fname;
      bool isLocal = aUrl.isLocalFile();
      if (isLocal) fname = aUrl.path();
      else
      {
         QNetworkRequest request(aUrl.url());
         QNetworkReply *reply = mNetworkManager->get(request);

         QEventLoop loop;
         connect(reply, SIGNAL(finished()), &loop, SLOT(quit()));
         loop.exec();

         if (reply->error() != QNetworkReply::NoError)
         {
            KMessageBox::error(mParent, reply->errorString());
            reply->deleteLater();
            return false;
         }

         QFile fout(fname);
         if (!fout.open(QIODevice::WriteOnly))
         {
            KMessageBox::error(mParent, fout.errorString());
            reply->deleteLater();
            return false;
         }

         fout.write(reply->readAll());
         fout.close();
         reply->deleteLater();
      }

      QFile in(fname);
      if (!in.open(QIODevice::ReadOnly))
      {
         KMessageBox::error(mParent, i18n("Cannot read temporary file: %1")
            .arg(in.errorString()));
         ok = false;
      }
      else
      {
         QByteArray data = in.readAll();
         QFile debugFile("/tmp/koverartist-cddb-raw.txt");
         if (debugFile.open(QIODevice::WriteOnly))
         {
            debugFile.write(data);
            debugFile.close();
         }

         mData = QString::fromUtf8(data);
         in.close();

         mActive = true;
         QStringList lines;
         splitString(lines, mData, mData.indexOf("\r\n")>0 ? "\r\n" : "\n");
         parseCddbEntry(lines);
         emit finished();
         mActive = false;
      }

      if (!isLocal && !fname.isEmpty())
         QFile::remove(fname);
   }

   return ok;
}


void CddbQuery::localCddbLookupFile(const QString& aPath, StringMap& aResults)
{
   QFile fin(aPath);
   QTextStream in(&fin);
   in.setCodec(QTextCodec::codecForName("UTF-8"));
   in.setAutoDetectUnicode(true);

   if (!fin.open(QIODevice::ReadOnly))
   {
      KMessageBox::error(mParent, i18n("Cannot read %1: %2").arg(fin.errorString()),
         i18n("Error")+" - KoverArtist", 0);
      return;
   }

   QString data = in.readAll();
   if (data.isEmpty()) return;

   int beg = data.indexOf("\nDTITLE=");
   int end = data.indexOf("\n", beg+1);
   if (beg<0 || end<beg)
   {
      logError("Malformed cddb file %1: contains no DTITLE line").arg(aPath);
      return;
   }

   QString title = data.mid(beg+8, end-beg-8).trimmed();
   aResults[title] = data;
}


void CddbQuery::localCddbLookupDir(const QString& aPath, StringMap& aResults)
{
   QDir dir(aPath, QString::null, QDir::Unsorted, QDir::Files|QDir::Dirs);
   if (!dir.exists()) return;

   const QFileInfoList& entries = dir.entryInfoList();
   QString path, fname;

   QFileInfoList::const_iterator it;
   for (it = entries.begin(); it != entries.end(); ++it)
   {
      const QFileInfo& entry = *it;
      path = entry.filePath();
      fname = entry.fileName();

      if (entry.isDir())
      {
         if (path.length()<1000 && fname[0]!='.')
            localCddbLookupDir(path, aResults);
      }
      else if (entry.isFile())
      {
         if (fname==mCddbIdStr)
            localCddbLookupFile(path, aResults);
      }
   }
}


bool CddbQuery::localCddbLookup()
{
   const KoverArtist::Settings* stg = KoverArtist::Settings::instance();
   const QStringList& lst = stg->cddbDirs;
   StringMap matches;

   for (QStringList::const_iterator it=lst.begin(); it!=lst.end(); ++it)
      localCddbLookupDir(*it, matches);

   int num = matches.count();
   if (num<=0) return false;

   QString key;
   if (num==1) key = matches.begin().key();
   else key = handleInexactMatch(matches.keys());

   if (key.isEmpty()) return false;

   QStringList lines;
   const QString& data = matches[key];
   splitString(lines, data, data.indexOf("\r\n")>0 ? "\r\n" : "\n");
   parseCddbEntry(lines);

   return true;
}


void CddbQuery::storeCddbFile(const QString& aGenre, const QString& aCddbId,
                              const QString& aData) const
{
   KoverArtist::Settings* stg = KoverArtist::Settings::instance();
   if (!stg->cddbCacheFiles || aData.isEmpty()) return;

   QString path = stg->cddbDirs[0] + '/' + aGenre;
   if (!QDir(path).exists() && !QDir("/").mkpath(path))
   {
      KMessageBox::error(mParent,
         i18n("Cannot create directory %1/%2 for cddb file storage: %3")
            .arg(stg->cddbDirs[0]).arg(aGenre).arg(strerror(errno)),
         i18n("Error")+" - KoverArtist", 0);
      return;
   }
   path += '/'+aCddbId;

   logInfo("Writing cddb file %1").arg(path);

   QFile fout(path);
   if (!fout.open(QIODevice::WriteOnly))
   {
      KMessageBox::error(mParent, i18n("Cannot write %1: %2")
         .arg(path).arg(fout.errorString()),
         i18n("Error")+" - KoverArtist", 0);
      return;
   }

   QByteArray data = aData.toUtf8();
   fout.write(data);
   fout.close();
}

#endif /*ENABLE_AUDIOCD*/
