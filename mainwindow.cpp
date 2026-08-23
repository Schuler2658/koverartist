#include <QCursor>
#include <QIcon>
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

#include "mainwindow.h"

#include "case.h"
#include "config.h"
#include "log.h"
#include "pref.h"
#include "preview.h"
#include "settings.h"
#include "tabdisc.h"
#include "taboptions.h"
#include "tabproject.h"
#include "utils.h"

#include "cdinfo.h"
#ifdef ENABLE_AUDIOCD
# include "cddbquery.h"
#endif

#include <kapplication.h>
#include <kcolorbutton.h>
#include <kconfig.h>
#include <kdeversion.h>
#include <keditlistbox.h>
#include <kfiledialog.h>
#include <kfontdialog.h>
#include <kglobal.h>
#include <khelpmenu.h>
#include <kiconloader.h>
#include <kio/netaccess.h>
#include <klineedit.h>
#include <klocale.h>
#include <kmenu.h>
#include <kmenubar.h>
#include <kmessagebox.h>
#include <kmimetype.h>
#include <kpushbutton.h>
#include <kstatusbar.h>
#include <kstdaccel.h>
#include <kstdaction.h>
#include <ktemporaryfile.h>
#include <kurl.h>
#include <kurlrequesterdlg.h>
#include <kurlrequester.h>

#include <QAction>
#include <QApplication>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QImageReader>
#include <QKeySequence>
#include <QProcess>
#include <QRegExp>
#include <QTemporaryFile>
#include <QLabel>
#include <QMenuBar>
#include <QPrinter>
#include <QPrintDialog>
#include <QStackedWidget>
#include <QTabBar>
#include <QTimer>
#include <QInputDialog>
#include <QDropEvent>
#include <QDragMoveEvent>
#include <QToolBar>
#include <QVBoxLayout>

#include <iostream>
#include <assert.h>

#define KOVERARTIST_GROUP_SPACING 8
#define KOVERARTIST_BUTTONBLOCK_SPACING 6

#define UPDATE_TIMER_MSEC 200


MainWindow::MainWindow()
:Inherited()
,mTitle(QString("KoverArtist %1").arg(VERSION))
,mProject()
,mRender(new KoverArtist::Renderer(&mProject))
,mPrinter(0)
#ifdef ENABLE_AUDIOCD
,mCddbQuery(new CddbQuery(this))
#else
,mCddbQuery(0)
#endif
,mCaptionLblFont()
,mIdActiveDisc(-1)
,mNumTabsNoDisc(0)
,mCddbDiscId(-1)
,mLocalFileName()
,mPixPreview()
,mUpdPreviewFront(true)
,mUpdPreviewBack(true)
,mRendering(false)
,mPreview(0)
,mTmrUpdate(new QTimer(this))
,mTmrCdCheck(new QTimer(this))
,mTmrDvdCheck(new QTimer(this))
,mAudioCdPresent(false)
,mDvdPresent(false)
,mTabBar(0)
,mStkSide(0)
,mBaseProject(0)
,mBaseOptions(0)
,mBaseDisc(0)
,mTabProject(0)
,mTabOptions(0)
{
   setAcceptDrops(true);
#ifdef ENABLE_AUDIOCD
   connect(mCddbQuery, SIGNAL(status(const QString&)), this, SLOT(changeStatusbar(const QString&)));
   connect(mCddbQuery, SIGNAL(finished()), this, SLOT(cddbQueryAudioCdDone()));
#endif /*ENABLE_AUDIOCD*/

#ifdef ENABLE_AUDIOCD
   mTmrCdCheck->setInterval(1000);
   connect(mTmrCdCheck, SIGNAL(timeout()), this, SLOT(checkAudioCd()));
   mTmrCdCheck->start();
#endif /*ENABLE_AUDIOCD*/

   mTmrDvdCheck->setInterval(2000);
   connect(mTmrDvdCheck, SIGNAL(timeout()), this, SLOT(checkDvd()));
   mTmrDvdCheck->start();

   KoverArtist::Case *c = KoverArtist::Case::findCase("cd-standard");
   if (c) mProject.setBox(*c);
   else mProject.setBox(KoverArtist::Case::standardCase());

   mTmrUpdate->setSingleShot(true);
   connect(mTmrUpdate, SIGNAL(timeout()), this, SLOT(updatePreviewTimeout()));

   mCaptionLblFont.setBold(true);

   QHBoxLayout* hbox;

   setWindowTitle(mTitle);
   resize(1024, 768);

   QWidget* base = new QWidget(this);
   setCentralWidget(base);

   QVBoxLayout* vbox = new QVBoxLayout(base);
   vbox->setMargin(4);
   vbox->setSpacing(0);

   hbox = new QHBoxLayout;
   vbox->addLayout(hbox, 0);

   mTabBar = new QTabBar(base);
   mTabBar->addTab(i18n("Project"));
   mTabBar->addTab(i18n("Options"));
   mTabBar->setCurrentIndex(0);
   connect(mTabBar, SIGNAL(currentChanged(int)), SLOT(switchToTab(int)));
   hbox->addWidget(mTabBar, 0);

   hbox->addStretch(10);

   hbox = new QHBoxLayout;
   vbox->addLayout(hbox, 1000);

   mStkSide = new QStackedWidget(base);

   mTabProject = new TabProject(&mProject, base);
   mTabIdProject = mStkSide->addWidget(mTabProject);
   connect(mTabProject, SIGNAL(changed()), SLOT(updatePreview()));

   mTabOptions = new TabOptions(&mProject, base);
   mTabIdOptions = mStkSide->addWidget(mTabOptions);
   connect(mTabOptions, SIGNAL(changed()), SLOT(updatePreview()));

   mTabDisc = new TabDisc(&mProject, base);
   mTabIdDisc = mStkSide->addWidget(mTabDisc);

   mStkSide->setAcceptDrops(true);
   mStkSide->installEventFilter(this);
   mTabProject->setAcceptDrops(true);
   mTabProject->installEventFilter(this);
   mTabOptions->setAcceptDrops(true);
   mTabOptions->installEventFilter(this);
   mTabDisc->setAcceptDrops(true);
   mTabDisc->installEventFilter(this);
   connect(mTabDisc, SIGNAL(changed()), SLOT(updatePreview()));

   mStkSide->setMinimumWidth(mStkSide->sizeHint().width());
   hbox->addWidget(mStkSide);

   connect(mTabBar, SIGNAL(currentChanged(int)),
           mStkSide, SLOT(setCurrentIndex(int)));

   mPreview = new Preview(base);
   mPreview->setFrameStyle(QFrame::StyledPanel|QFrame::Sunken);
   mPreview->setScaledContents(false);
   mPreview->setAlignment(Qt::AlignLeft|Qt::AlignTop);
   mPreview->setMinimumSize(100, 100);
   connect(mPreview, SIGNAL(updateRequest()), SLOT(updatePreview()), Qt::QueuedConnection);
   hbox->addWidget(mPreview, 100);

   setupActions();
   setupMenuBar();
   setupToolBar();

   connect(&mProject, SIGNAL(discsChanged()), SLOT(updateDiscsTabBar()));

   mTmrUpdate->setSingleShot(true);
   mTmrUpdate->setInterval(UPDATE_TIMER_MSEC);
   connect(&mProject, SIGNAL(changed()), mTmrUpdate, SLOT(start()));

   updateContents();
   mTabBar->setCurrentIndex(mTabIdDisc);
   mStkSide->setCurrentIndex(mTabIdDisc);

   switchToTab(mTabIdDisc);

   setAcceptDrops(true);
}



MainWindow::~MainWindow()
{
//    KSharedConfigPtr cfg = KGlobal::config();
//    if (mRecentFiles && cfg) mRecentFiles->saveEntries(cfg);

   delete mRender;

#ifdef ENABLE_AUDIOCD
   delete mCddbQuery;
#endif /*ENABLE_AUDIOCD*/
}


void MainWindow::setupActions()
{
   // File actions
   createAction("fileNew", i18n("&New"), "Ctrl+N", 0, SLOT(fileNew()), "document-new");
   createAction("fileOpen", i18n("&Open..."), "Ctrl+O", 0, SLOT(fileOpen()), "document-open");
   createAction("fileSave", i18n("&Save"), "Ctrl+S", 0, SLOT(fileSave()), "document-save");
   createAction("fileSaveAs", i18n("Save &As..."), 0, 0, SLOT(fileSaveAs()), "document-save-as");
   createAction("fileRevert", i18n("Re&vert"), 0, 0, SLOT(fileRevert()), "document-revert");
   createAction("filePrint", i18n("&Print..."), "Ctrl+P", 0, SLOT(filePrint()), "document-print");
   createAction("imageImportUrl", i18n("Import image from &URL..."), 0, 0, SLOT(imageImportUrl()), "insert-image");
   createAction("exit", i18n("&Quit"), "Ctrl+Q", 0, SLOT(close()), "application-exit");

   // Disc actions
   createAction("discNew", i18n("&New Disc"), 0, 0, SLOT(discNew()), "document-new");
   createAction("discDelete", i18n("&Delete Disc"), 0, 0, SLOT(discDelete()), "document-close");
   createAction("discClear", i18n("&Clear Disc"), 0, 0, SLOT(discClear()), "edit-clear");
   createAction("discFront", i18n("Move Disc to &Front"), 0, 0, SLOT(discFront()), "go-previous");
   createAction("discBack", i18n("Move Disc to &Back"), 0, 0, SLOT(discBack()), "go-next");
#ifdef ENABLE_AUDIOCD
   createAction("discImportCddb", i18n("&Import &Audio-CD"), 0, 0, SLOT(discImportCddb()), "mixer-cd");
#endif /*ENABLE_AUDIOCD*/
   createAction("discImport", i18n("&Import Disc"), 0, 0, SLOT(discImport()), "document-import");
   createAction("discImportDvd", i18n("Import &DVD"), 0, 0, SLOT(discImportDvd()), "media-optical-dvd");
   createAction("discExport", i18n("&Export Disc"), 0, 0, SLOT(discExport()), "document-export");

   // Extras
   createAction("searchCoverImages", i18n("&Search for cover images..."), 0, 0, SLOT(searchCoverImages()), "edit-find");

   // Settings
   createAction("settings", i18n("&Settings..."), 0, 0, SLOT(settings()), "configure");

   // Others
   createAction("redisplay", i18n("&Redisplay"), 0, 0, SLOT(redisplay()), "view-refresh");
   createAction("windowNew", i18n("New Window"), 0, 0, SLOT(windowNew()), "window-new");

   // Help
   createAction("about", i18n("About"), 0, 0, SLOT(about()));
}


void MainWindow::setupMenuBar()
{
   mMnuFile = menuBar()->addMenu(i18n("&File"));
   mMnuFile->addAction(mActions["windowNew"]);
   mMnuFile->addSeparator();
   mMnuFile->addAction(mActions["fileNew"]);
   mMnuFile->addAction(mActions["fileOpen"]);
   mMnuFile->addSeparator();
   mMnuFile->addAction(mActions["fileSave"]);
   mMnuFile->addAction(mActions["fileSaveAs"]);
   mMnuFile->addAction(mActions["fileRevert"]);
   mMnuFile->addSeparator();
   mMnuFile->addAction(mActions["filePrint"]);
   mMnuFile->addAction(mActions["imageImportUrl"]);
   mMnuFile->addSeparator();
   mMnuFile->addAction(mActions["exit"]);

   mMnuDisc = menuBar()->addMenu(i18n("&Disc"));
   mMnuDisc->addAction(mActions["discClear"]);
   mMnuDisc->addSeparator();
#ifdef ENABLE_AUDIOCD
   mMnuDisc->addAction(mActions["discImportCddb"]);
#endif /*ENABLE_AUDIOCD*/
   mMnuDisc->addAction(mActions["discImportDvd"]);
   mMnuDisc->addAction(mActions["discImport"]);
   mMnuDisc->addAction(mActions["discExport"]);
   mMnuDisc->addSeparator();

   QMenu* mnuExtras = menuBar()->addMenu(i18n("&Extras"));
   mnuExtras->addAction(mActions["searchCoverImages"]);

   QMenu* mnuSettings = menuBar()->addMenu(i18n("&Settings"));
   mnuSettings->addAction(mActions["settings"]);

   menuBar()->addMenu(helpMenu());
}


void MainWindow::setupToolBar()
{
   QToolBar* toolBar = new QToolBar(i18n("Main Toolbar"), this);

   toolBar->addAction(mActions["fileNew"]);
   toolBar->addAction(mActions["fileOpen"]);
   toolBar->addAction(mActions["fileSave"]);
   toolBar->addAction(mActions["filePrint"]);
   toolBar->addSeparator();
   toolBar->addSeparator();
   toolBar->addAction(mActions["discClear"]);
   toolBar->addAction(mActions["discImport"]);
   toolBar->addAction(mActions["discImportCddb"]);
   toolBar->addAction(mActions["discImportDvd"]);
   toolBar->addSeparator();
   toolBar->addAction(mActions["redisplay"]);

   addToolBar(toolBar);
}


QAction* MainWindow::createAction(const QString& aActionName, const QString& aText, const char* aShortcut,
                                  QObject* aObject, const char* aSlotName, const char* aIconName)
{
   assert(mActions.find(aActionName)==mActions.end());

   QString iconName = aIconName ? aIconName : aActionName.toLower();

   QIcon icon = KoverArtist::icon(iconName);

   QAction* act = new QAction(icon, aText, this);
   if (aShortcut && *aShortcut) act->setShortcut(QKeySequence(aShortcut));
   connect(act, SIGNAL(triggered(bool)), aObject ? aObject : this, aSlotName);

   mActions[aActionName] = act;
   return act;
}


QPushButton* MainWindow::createButton(const char* aIcon, QWidget* aParent,
                                      const char* aSlot, QBoxLayout* aBox) const
{
   QPushButton *btn;
   btn = new QPushButton(KoverArtist::icon(aIcon), 0, aParent);
   btn->setFixedSize(btn->sizeHint());
   connect(btn, SIGNAL(clicked()), aSlot);

   if (aBox) aBox->addWidget(btn);

   return btn;
}


QLabel* MainWindow::createCaptionLabel(const QString& aText, QWidget* aParent) const
{
   QLabel* lbl = new QLabel(aText, aParent);
   lbl->setFont(mCaptionLblFont);
   lbl->setFixedSize(lbl->sizeHint());
   return lbl;
}


void MainWindow::updateContents()
{
   updateTitle();
   updateDiscsTabBar();

   mTabProject->updateContents();
   mTabOptions->updateContents();

   scheduleUpdatePreview(50);
}


void MainWindow::updateTitle()
{
   QString url = mProject.url().path();
   if (url.isEmpty()) url = i18n("unnamed")+".koap";
   else
   {
      int idx = url.lastIndexOf('/');
      if (idx>=0) url = url.mid(idx+1);
   }
   QString titleStr = url;
   if (mProject.isModified()) titleStr += " ["+i18n("modified")+"]";
   titleStr += " - " + mTitle + " ";
   setWindowTitle(titleStr);
}


void MainWindow::updateDiscsTabBar()
{
   const int numDiscs = qMax(0, mProject.count());
   while (mTabBar->count()-2 > numDiscs)
      mTabBar->removeTab(mTabBar->count()-1);

   for (int i=mTabBar->count()-2; i<numDiscs; ++i)
      mTabBar->addTab(i18n("Disc %1").arg(i+1));
}


#if 0
bool MainWindow::load(const QString& aUrl)
{
   bool upd = updatesEnabled();
   setUpdatesEnabled(false);
   qApp->setOverrideCursor(Qt::WaitCursor);

   bool ok = mProject.load(aUrl, this);
   bool mod = mProject.isModified();
   updateFromProject();
   updateDiscFromProject();
   if (!mod) mProject.clearModified();
   changeCaption();

//    if (ok && mRecentFiles)
//       mRecentFiles->addURL(aUrl);

   qApp->restoreOverrideCursor();
   setUpdatesEnabled(upd);
   updatePreview(100);

   return ok;
}
#endif


bool MainWindow::save(const KUrl& aUrl)
{
   if (!mProject.save(aUrl, this)) return false;

//    if (mRecentFiles)
//       mRecentFiles->addURL(aUrl);

   mTmrUpdate->stop();
   changeCaption();

   return true;
}


void MainWindow::modified()
{
   if (mProject.isModified()) return;
   mProject.modified();
   changeCaption();
}


bool MainWindow::queryClose()
{
   if (mProject.isModified())
   {
      QString nm = mProject.url().path();
      if (nm.isEmpty()) nm = "unnamed.koap";

      QMessageBox msgBox(this);
      msgBox.setWindowTitle(i18n("Confirm Close") + " - KoverArtist");
      msgBox.setText(i18n("The project \"%1\" has been modified.").arg(nm));
      msgBox.setInformativeText(i18n("Do you want to save your changes or discard them?"));
      msgBox.setIcon(QMessageBox::Question);

      QPushButton *saveButton =
         msgBox.addButton(QMessageBox::Save);
      QPushButton *discardButton =
         msgBox.addButton(QMessageBox::Discard);
      QPushButton *cancelButton =
         msgBox.addButton(QMessageBox::Cancel);

      saveButton->setIcon(QIcon("/usr/share/icons/oxygen/base/48x48/actions/document-save.png"));
      discardButton->setIcon(QIcon("/usr/share/icons/oxygen/base/48x48/actions/document-close.png"));
      cancelButton->setIcon(QIcon("/usr/share/icons/oxygen/base/48x48/actions/dialog-cancel.png"));

      msgBox.exec();

      if (msgBox.clickedButton() == cancelButton)
         return false;
      if (msgBox.clickedButton() == saveButton)
         if (!fileSave()) return false;
   }

   return true;
}


bool MainWindow::isImageFile(const QString& aFileName) const
{
   QString ext = KoverArtist::Project::fileExt(aFileName).toLower();

   QList<QByteArray> fmts = QImageReader::supportedImageFormats();
   QList<QByteArray>::const_iterator it;

   for (it = fmts.begin(); it != fmts.end(); ++it)
      if (QString(*it).toLower() == ext)
         return true;

   return false;
}


bool MainWindow::canDecode(const QString& aUrl) const
{
   QString fname = aUrl;
   if (KoverArtist::Project::canLoad(fname)) return true;
   if (KoverArtist::Disc::canLoad(fname)) return true;

#ifdef ENABLE_AUDIOCD
   if (CddbQuery::canDecode(aUrl)) return true;
#endif /*ENABLE_AUDIOCD*/

   return isImageFile(fname);
}


bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
   Q_UNUSED(watched);

   if (event->type() == QEvent::DragEnter)
   {
      QDragEnterEvent *e =
         static_cast<QDragEnterEvent *>(event);

      const QMimeData *m = e->mimeData();

      if (m->hasUrls() ||
          m->hasText() ||
          m->hasFormat("image/jpeg") ||
          m->hasFormat("image/jpg") ||
          m->hasFormat("image/png"))
      {
         e->setDropAction(Qt::CopyAction);
         e->accept();
         return true;
      }
   }
   else if (event->type() == QEvent::DragMove)
   {
      QDragMoveEvent *e =
         static_cast<QDragMoveEvent *>(event);

      const QMimeData *m = e->mimeData();

      if (m->hasUrls() ||
          m->hasText() ||
          m->hasFormat("image/jpeg") ||
          m->hasFormat("image/jpg") ||
          m->hasFormat("image/png"))
      {
         e->setDropAction(Qt::CopyAction);
         e->accept();
         return true;
      }
   }
   else if (event->type() == QEvent::Drop)
   {
      QDropEvent *e =
         static_cast<QDropEvent *>(event);

      dropEvent(e);
      return true;
   }

   return Inherited::eventFilter(watched, event);
}


void MainWindow::dragEnterEvent(QDragEnterEvent *e)
{
   const QMimeData *mime = e->mimeData();

   if (mime->hasUrls() ||
       mime->hasText() ||
       mime->hasFormat("image/jpeg") ||
       mime->hasFormat("image/jpg") ||
       mime->hasFormat("image/png") ||
       mime->hasFormat("text/x-moz-url"))
   {
      e->setDropAction(Qt::CopyAction);
      e->accept();
   }
   else
   {
      e->ignore();
   }
}


void MainWindow::dragMoveEvent(QDragMoveEvent *e)
{
   const QMimeData *mime = e->mimeData();

   if (mime->hasUrls() ||
       mime->hasText() ||
       mime->hasFormat("image/jpeg") ||
       mime->hasFormat("image/jpg") ||
       mime->hasFormat("image/png") ||
       mime->hasFormat("text/x-moz-url"))
   {
      e->setDropAction(Qt::CopyAction);
      e->accept();
   }
   else
   {
      e->ignore();
   }
}


void MainWindow::dragLeaveEvent(QDragLeaveEvent *e)
{
   std::cerr << "### DRAG LEAVE ###" << std::endl;
   e->accept();
}

bool MainWindow::imageDropped(const KUrl &aUrl, const QPoint& aPos)
{
   QMenu mnu(this);

   QAction *front = mnu.addAction(i18n("Use for front side"));
   QAction *back = mnu.addAction(i18n("Use for back side"));
   mnu.addSeparator();
   QAction *cancel = mnu.addAction(i18n("Cancel"));

   QAction *chosen = mnu.exec(aPos);

   if (!chosen || chosen == cancel)
      return false;

   QString fileName;
   bool temporary = false;

   if (aUrl.isLocalFile())
   {
      fileName = aUrl.toLocalFile();
   }
   else
   {
      if (!KIO::NetAccess::download(aUrl, fileName, this))
      {
         KMessageBox::error(this, KIO::NetAccess::lastErrorString());
         return false;
      }
      temporary = true;
   }

   if (fileName.isEmpty())
      return false;

   bool ok = false;

   if (chosen == front)
   {
      ok = mProject.imgFront().load(fileName);
      if (ok)
         updatePreviewFront();
   }
   else if (chosen == back)
   {
      ok = mProject.imgBack().load(fileName);
      if (ok)
         updatePreviewBack();
   }

   if (temporary)
      KIO::NetAccess::removeTempFile(fileName);

   if (!ok)
      return false;

   modified();
   return true;
}

void MainWindow::dropEvent(QDropEvent *e)
{
   const QMimeData *mime = e->mimeData();

   // Firefox liefert beim Ziehen eines Webbildes oft direkt die Bilddaten.
   QString suffix;
   QByteArray imageData;

   if (mime->hasFormat("image/jpeg"))
   {
      suffix = ".jpg";
      imageData = mime->data("image/jpeg");
   }
   else if (mime->hasFormat("image/jpg"))
   {
      suffix = ".jpg";
      imageData = mime->data("image/jpg");
   }
   else if (mime->hasFormat("image/png"))
   {
      suffix = ".png";
      imageData = mime->data("image/png");
   }

   if (!imageData.isEmpty())
   {
      QString sourceFile =
         QDir::tempPath() + "/koverartist-web-drop.jpg";

      QFile file(sourceFile);

      if (!file.open(QIODevice::WriteOnly))
      {
         e->ignore();
         return;
      }

      file.write(imageData);
      file.close();

      QString imageFile = sourceFile;

      // Qt4 in the AppImage has no usable JPEG plugin.
      // Convert the browser JPEG to BMP with system ffmpeg.
      if (suffix == ".jpg")
      {
         QString bmpFile =
            QDir::tempPath() + "/koverartist-web-drop.bmp";

         QString cmd =
            QString("ffmpeg -y -loglevel error "
                    "-i \"%1\" \"%2\"")
               .arg(sourceFile)
               .arg(bmpFile);

         if (system(cmd.toLocal8Bit().constData()) != 0 ||
             !QFileInfo(bmpFile).exists() ||
             QFileInfo(bmpFile).size() == 0)
         {
            QFile::remove(sourceFile);
            QFile::remove(bmpFile);
            e->ignore();
            return;
         }

         QFile::remove(sourceFile);
         imageFile = bmpFile;
      }

      KUrl localUrl(QUrl::fromLocalFile(imageFile));

      bool ok = imageDropped(localUrl, QCursor::pos());

      QFile::remove(imageFile);

      if (ok)
         e->acceptProposedAction();
      else
         e->ignore();

      return;
   }

   QList<QUrl> urls = e->mimeData()->urls();

   if (urls.isEmpty() && mime->hasText())
   {
      QString text = mime->text().trimmed();

      if (text.startsWith("http://") ||
          text.startsWith("https://"))
      {
         urls.append(QUrl(text));
      }
   }

   if (urls.isEmpty())
   {
      e->ignore();
      return;
   }


   if (urls.isEmpty())
   {
      e->ignore();
      return;
   }

   QUrl url = urls.first();

   std::cerr << "### DROP URL: "
             << url.toString().toStdString()
             << " ###" << std::endl;

   // Google image search provides the real image URL as
   // the "imgurl=" query parameter.
   if (!url.isLocalFile())
   {
      QString urlString = url.toString();
      QString marker = "imgurl=";
      int pos = urlString.indexOf(marker);

      if (pos >= 0)
      {
         QString imageUrl = urlString.mid(pos + marker.length());

         int end = imageUrl.indexOf("&");
         if (end >= 0)
            imageUrl = imageUrl.left(end);

         imageUrl = QUrl::fromPercentEncoding(
            imageUrl.toUtf8());

         if (!imageUrl.isEmpty())
         {
            std::cerr << "### EXTRACTED IMAGE URL: "
                      << imageUrl.toStdString()
                      << " ###" << std::endl;

            url = QUrl(imageUrl);
         }
      }
   }

   QString convertedImageFile;

   if (url.isLocalFile())
   {
      QString fileName = url.toLocalFile();
      QString ext = KoverArtist::Project::fileExt(fileName).toLower();

      if (ext == "jpg" || ext == "jpeg")
      {
         QString bmpFile =
            QDir::tempPath() + "/koverartist-web-drop-local.bmp";

         QString cmd =
            QString("ffmpeg -y -loglevel error "
                    "-i \"%1\" \"%2\"")
               .arg(fileName)
               .arg(bmpFile);

         if (system(cmd.toLocal8Bit().constData()) != 0 ||
             !QFileInfo(bmpFile).exists() ||
             QFileInfo(bmpFile).size() == 0)
         {
            QFile::remove(bmpFile);
            e->ignore();
            return;
         }

         convertedImageFile = bmpFile;
         url = QUrl::fromLocalFile(bmpFile);
         fileName = bmpFile;
      }

      if (!isImageFile(fileName))
      {
         QFile::remove(convertedImageFile);
         std::cerr << "### NOT AN IMAGE ###" << std::endl;
         e->ignore();
         return;
      }
   }

   KUrl kurl(url);

   if (imageDropped(kurl, mapToGlobal(e->pos())))
   {
      QFile::remove(convertedImageFile);
      std::cerr << "### DROP SUCCESS ###" << std::endl;
      e->acceptProposedAction();
   }
   else
   {
      QFile::remove(convertedImageFile);
      std::cerr << "### DROP FAILED ###" << std::endl;
      e->ignore();
   }
}


bool MainWindow::load(const KUrl& aUrl)
{
   if (!mProject.load(aUrl))
      return false;

   mTabDisc->setDisc(&mProject.disc(0));
   updateContents();

   return true;
}


void MainWindow::windowNew()
{
   MainWindow *mw = new MainWindow;
   mw->show();
}


void MainWindow::imageImportUrl()
{

   KUrl url = KUrlRequesterDialog::getUrl(
      QString(),
      this,
      i18n("Import image from URL"));

   if (url.isEmpty())
      return;

   QString fileName;
   bool temporary = false;

   if (url.isLocalFile())
   {
      fileName = url.toLocalFile();
   }
   else
   {
      if (!KIO::NetAccess::download(url, fileName, this))
      {
         KMessageBox::error(
            this,
            KIO::NetAccess::lastErrorString(),
            i18n("Image import failed"));
         return;
      }

      temporary = true;
   }

   QMenu menu(this);

   QAction *front = menu.addAction(i18n("Use for front side"));
   QAction *back = menu.addAction(i18n("Use for back side"));
   menu.addSeparator();
   QAction *cancel = menu.addAction(i18n("Cancel"));

   QAction *chosen = menu.exec(
      mapToGlobal(QPoint(width() / 2, height() / 2)));

   if (!chosen || chosen == cancel)
   {
      if (false && temporary)
         KIO::NetAccess::removeTempFile(fileName);
      return;
   }

   bool ok = false;

   if (chosen == front)
   {
      ok = mProject.imgFront().load(fileName);

      if (ok)
         updatePreviewFront();
   }
   else if (chosen == back)
   {
      ok = mProject.imgBack().load(fileName);

      if (ok)
         updatePreviewBack();
   }

   if (!ok)
   {
      KMessageBox::error(
         this,
         i18n("The downloaded file is not a valid image."),
         i18n("Image import failed"));
   }
   else
   {
   mActions["discImportCddb"]->setEnabled(true);
      modified();
   updateContents();
   }

   if (false && temporary)
      KIO::NetAccess::removeTempFile(fileName);
}


void MainWindow::fileNew()
{
   mProject.clear();

   KoverArtist::Case *c = KoverArtist::Case::findCase("cd-standard");
   if (c) mProject.setBox(*c);
   else mProject.setBox(KoverArtist::Case::standardCase());

   mIdActiveDisc = 0;
   updateContents();
   updateDiscsTabBar();
   switchToTab(mTabIdDisc);

   QList<QWidget *> widgets = findChildren<QWidget *>();
   foreach (QWidget *w, widgets)
   {
      w->setAcceptDrops(true);
      w->installEventFilter(this);
   }

   setAcceptDrops(true);
}



void MainWindow::fileRevert()
{
   if (mProject.url().isEmpty()) return;
   if (!queryClose()) return;
   load(mProject.url());
}


void MainWindow::fileOpen()
{
   if (!queryClose()) return;

   QString dirPath = mProject.dirPath();
   if (dirPath.isEmpty()) dirPath = QDir::currentPath();

   QString filter = QString("*.koap *.kiap *.kmf|%1\n*.koap|%2\n*.kiap|%3\n*.kmf|%4\n*|%5")
      .arg(i18n("All Supported Files"))
      .arg(i18n("KoverArtist Projects"))
      .arg(i18n("KinoArtist Projects"))
      .arg(i18n("KMediaFactory Projects"))
      .arg(i18n("All Files"));

   QString fileName = QFileDialog::getOpenFileName(
      this,
      i18n("Open Project") + " - KoverArtist",
      dirPath,
      filter
   );

   if (!fileName.isEmpty())
      load(KUrl::fromLocalFile(fileName));
}


bool MainWindow::fileSave()
{
   if (mProject.url().isEmpty())
      return fileSaveAs();
   return save(mProject.url());
}


bool MainWindow::fileSaveAs()
{
   QString dirPath = mProject.url().path();
   if (dirPath.isEmpty())
      dirPath = QDir::currentPath();

   QString fileName = QFileDialog::getSaveFileName(
      this,
      i18n("Save Project") + " - KoverArtist",
      dirPath,
      i18n("KoverArtist Projects (*.koap);;All Files (*)")
   );

   if (fileName.isEmpty())
      return false;

   if (!fileName.endsWith(".koap", Qt::CaseInsensitive))
      fileName += ".koap";

   KUrl url = KUrl::fromLocalFile(fileName);

   bool ok = mProject.save(url);
   updateContents();

   return ok;
}

void MainWindow::filePrint()
{
   if (!mPrinter)
   {
      mPrinter = new QPrinter;
      mPrinter->setOrientation(QPrinter::Portrait);
//       mPrinter->setResolution(200);
   }

   QPrintDialog dlg(mPrinter, this);
   if (dlg.exec() == QDialog::Accepted)
   {
      logInfo("Printer resolution: %1 dpi").arg(mPrinter->resolution());
      KoverArtist::Renderer render(&mProject);
      render.render(mPrinter, false);
   }
}


void MainWindow::discClear()
{
   if (mIdActiveDisc<0) return;
   KoverArtist::DiscVector& discs = mProject.discs();
   KoverArtist::Disc& disc = discs[mIdActiveDisc];

   if (!disc.isEmpty())
   {
      int ret = QMessageBox::question(this, i18n("Clear disc") + " - KoverArtist",
                                      i18n("The current disc is not empty.\nContinue and clear it?"),
                                      QMessageBox::Ok|QMessageBox::Cancel, QMessageBox::Ok
                                     );
      if (ret != QMessageBox::Ok)
         return;
   }

   disc = KoverArtist::Disc();

   // Coverbilder ebenfalls vollständig leeren.
   mProject.imgFront() = KoverArtist::Image();
   mProject.imgBack() = KoverArtist::Image();

   mProject.setTitle("");
   mProject.setSubTitle("");
   mTabDisc->updateContents();
   mTabProject->updateContents();
   modified();
   updatePreviewNow();
}


void MainWindow::discNew()
{
   KoverArtist::DiscVector& discs = mProject.discs();
   if (mIdActiveDisc<0)
   {
      discs.append(KoverArtist::Disc());
   }
   else
   {
      KoverArtist::DiscVector::iterator it = mProject.discIt(mIdActiveDisc);
      discs.insert(it, KoverArtist::Disc());
   }

   updateDiscsTabBar();
   if (mIdActiveDisc>0) mTabDisc->updateContents();
   else mTabBar->setCurrentIndex(mTabIdDisc + discs.count() - 1);

   modified();
   updatePreviewBack();
}


void MainWindow::discDelete()
{
   if (mIdActiveDisc<0) return;
   KoverArtist::DiscVector& discs = mProject.discs();
   KoverArtist::DiscVector::iterator it = mProject.discIt(mIdActiveDisc);

   if (!it->isEmpty())
   {
      int ret = QMessageBox::question(this, i18n("Delete disc") + " - KoverArtist",
                                 i18n("The current disc is not empty.\nContinue and delete it?"),
                                 QMessageBox::Ok|QMessageBox::Cancel, QMessageBox::Ok
                                 );

      if (ret != QMessageBox::Ok) return;
   }

   discs.erase(it);

   if (mIdActiveDisc>=int(discs.count()))
      mIdActiveDisc = discs.count()-1;

   mTabBar->setCurrentIndex(mTabIdDisc + mIdActiveDisc);
   updateDiscsTabBar();
   mTabDisc->updateContents();
   modified();
   updatePreviewBack();
}


void MainWindow::discFront()
{
   if (mIdActiveDisc<1) return;
   KoverArtist::DiscVector& discs = mProject.discs();
   KoverArtist::Disc d = discs[mIdActiveDisc];
   discs[mIdActiveDisc] = discs[mIdActiveDisc-1];
   discs[mIdActiveDisc-1] = d;
   mTabBar->setCurrentIndex(mTabIdDisc + mIdActiveDisc - 1);
   modified();
   updatePreviewBack();
}


void MainWindow::discBack()
{
   if (mIdActiveDisc<0 || mIdActiveDisc>=mProject.count()-1) return;
   KoverArtist::DiscVector& discs = mProject.discs();
   KoverArtist::Disc d = discs[mIdActiveDisc];
   discs[mIdActiveDisc] = discs[mIdActiveDisc+1];
   discs[mIdActiveDisc+1] = d;
   mTabBar->setCurrentIndex(mTabIdDisc + mIdActiveDisc + 1);
   modified();
   updatePreviewBack();
}




bool MainWindow::confirmDiscNotEmpty(int aDiscIdx)
{
   int ret = QMessageBox::question(this, i18n("Import disc") + " - KoverArtist",
                           i18n("Disc #%1 is not empty.\nContinue and replace it?").arg(aDiscIdx+1),
                           QMessageBox::Ok|QMessageBox::Cancel, QMessageBox::Ok
                           );

   return ret==QMessageBox::Ok;
}


void MainWindow::checkAudioCd()
{

 #ifdef ENABLE_AUDIOCD

   CdInfo cd(KoverArtist::Settings::instance()->cdDevice);

   if (!cd.readDisc())
   {
      if (mAudioCdPresent)
      {
         mAudioCdPresent = false;

         if (mIdActiveDisc >= 0 && mIdActiveDisc < mProject.count())
         {
            mProject.disc(mIdActiveDisc) = KoverArtist::Disc();
            mTabDisc->updateContents();
            modified();
            updatePreviewBack();
          }
      }

      return;
    }

   QString discId = cd.discid();
   if (discId.isEmpty())
      return;

   if (mAudioCdPresent)
      return;

   mAudioCdPresent = true;

   mCddbDiscId = mIdActiveDisc;
   if (mCddbDiscId < 0) mCddbDiscId = 0;

   mCddbQuery->cddbQueryAudioCd();
#endif
}


void MainWindow::cddbQueryAudioCdDone()
{
#ifdef ENABLE_AUDIOCD
   int num = mProject.count();
   if (mCddbDiscId<0)
   {
      mCddbDiscId = mIdActiveDisc;
      if (mCddbDiscId<0) mCddbDiscId = 0;
   }
   if (mCddbDiscId>=num)
   {
      mProject.resize(num+1);
      mCddbDiscId = num;
   }

   mProject.disc(mCddbDiscId) = mCddbQuery->disc();

   if (mProject.title().isEmpty() &&
       KoverArtist::Settings::instance()->cddbAutoSetTitle)
   {
      QString t = mCddbQuery->disc().title();
      int idx = t.indexOf('/');
      if (idx>0)
      {
         QString title = t.mid(idx+1).trimmed();
         title.replace(QString::fromUtf8("\xc3\x82\xc2\xb4"),
                       QString::fromUtf8("\xc2\xb4"));
         mProject.setTitle(title);
         mProject.setSubTitle(t.left(idx).trimmed());
      }
      else
      {
         t.replace(QString::fromUtf8("\xc3\x82\xc2\xb4"),
                   QString::fromUtf8("\xc2\xb4"));
         mProject.setTitle(t);
      }
   }

   updateContents();
   mActions["discImportCddb"]->setEnabled(true);
   modified();
   updateContents();
   switchToTab(mTabIdDisc);

   mCddbDiscId = -1;
#endif /*ENABLE_AUDIOCD*/
}


void MainWindow::discImportCddb()
{
#ifdef ENABLE_AUDIOCD
   mCddbDiscId = mIdActiveDisc;
   if (mCddbDiscId<0) mCddbDiscId = 0;

   if (!mProject.disc(mCddbDiscId).isEmpty() && !confirmDiscNotEmpty(mCddbDiscId))
      return;

   mCddbQuery->cddbQueryAudioCd();
#else
   logWarning("Audio-cd support was disabled at compile time");
#endif /*ENABLE_AUDIOCD*/
}


void MainWindow::checkDvd()
{
   QProcess dvdCheck;

   dvdCheck.start("lsdvd", QStringList() << "/dev/sr0");

   if (!dvdCheck.waitForStarted(2000))
      return;

   if (!dvdCheck.waitForFinished(10000))
   {
      dvdCheck.kill();
      return;
   }

   if (dvdCheck.exitStatus() != QProcess::NormalExit ||
       dvdCheck.exitCode() != 0)
   {
      if (mDvdPresent)
         mDvdPresent = false;

      return;
   }

   QString output =
      QString::fromLocal8Bit(dvdCheck.readAllStandardOutput());

   bool dvdFound =
      output.contains("Disc Title:") &&
      output.contains("Title:");

   if (!dvdFound)
   {
      if (mDvdPresent)
         mDvdPresent = false;

      return;
   }

   if (mDvdPresent)
      return;

   // DVD neu eingelegt.
   mDvdPresent = true;

   // Audio-CD-Erkennung hat Vorrang.
   if (mAudioCdPresent)
      return;

   logInfo("DVD: automatic disc detection");

   discImportDvd();
}


void MainWindow::discImportDvd()
{
   int id = mIdActiveDisc;
   if (id < 0) id = 0;

   KoverArtist::Disc& disc = mProject.disc(id);

   if (!disc.isEmpty() && !confirmDiscNotEmpty(id))
      return;

   QProcess lsdvd;

   logInfo("DVD: starting lsdvd");
   logInfo("DVD: PATH = [%1]").arg(QString::fromLocal8Bit(qgetenv("PATH")));

   lsdvd.start("lsdvd", QStringList() << "/dev/sr0");

   logInfo("DVD: process state after start = %1").arg((int)lsdvd.state());

   if (!lsdvd.waitForStarted(5000))
   {
      logInfo("DVD: waitForStarted FAILED");
      logInfo("DVD: error = %1").arg((int)lsdvd.error());
      logInfo("DVD: errorString = [%1]").arg(lsdvd.errorString());

      KMessageBox::error(this,
         i18n("Could not start lsdvd.\\n\\n%1").arg(lsdvd.errorString()));
      return;
   }

   logInfo("DVD: lsdvd started successfully");

   if (!lsdvd.waitForFinished(60000))
   {
      lsdvd.kill();
      KMessageBox::error(this,
         i18n("Could not read the DVD.\n\nlsdvd did not finish in time."));
      return;
   }

   if (lsdvd.exitStatus()!=QProcess::NormalExit || lsdvd.exitCode()!=0)
   {
      QString err = QString::fromLocal8Bit(lsdvd.readAllStandardError());
      KMessageBox::error(this,
         i18n("Could not read the DVD.\n\n%1").arg(err));
      return;
   }

   QString output = QString::fromLocal8Bit(lsdvd.readAllStandardOutput());
   logInfo("DVD RAW OUTPUT BEGIN");
   logInfo("%1").arg(output);
   logInfo("DVD RAW OUTPUT END");

   QRegExp titleRx(
      "^Title:\\s*(\\d+),\\s*Length:\\s*([0-9:.]+)\\s+"
      "Chapters:\\s*(\\d+),\\s*Cells:\\s*(\\d+),\\s*"
      "Audio streams:\\s*(\\d+),\\s*Subpictures:\\s*(\\d+)"
   );

   QString dvdTitle = i18n("DVD");

   QStringList outputLines = output.split('\n');
   foreach (const QString& rawLine, outputLines)
   {
      QString line = rawLine.trimmed();

      logInfo("DVD lsdvd line: [%1]").arg(line);

      if (line.startsWith("Disc Title:"))
      {
         dvdTitle = line.mid(QString("Disc Title:").length()).trimmed();
         logInfo("DVD title detected: [%1]").arg(dvdTitle);
         break;
      }
   }

   double longestSeconds = -1.0;

   QStringList lines = output.split('\n');

   foreach (const QString& line, lines)
   {
      if (titleRx.indexIn(line) < 0)
         continue;

      const QString length = titleRx.cap(2);

      QStringList parts = length.split(':');
      if (parts.count()!=3)
         continue;

      bool okH = false, okM = false, okS = false;
      int h = parts[0].toInt(&okH);
      int m = parts[1].toInt(&okM);
      double sec = parts[2].toDouble(&okS);

      if (!okH || !okM || !okS)
         continue;

      double total = h * 3600.0 + m * 60.0 + sec;

      if (total > longestSeconds)
         longestSeconds = total;
   }

   if (longestSeconds < 0.0)
   {
      KMessageBox::error(this,
         i18n("No DVD titles were found."));
      return;
   }

   // The longest DVD title is treated as the film.
   int totalMinutes = int((longestSeconds + 30.0) / 60.0);
   QString filmEntry = i18n("Film | %1 Minuten").arg(totalMinutes);

   // Convert DVD-style underscores to normal spaces.
   dvdTitle.replace('_', ' ');
   dvdTitle = dvdTitle.trimmed();

   // Build a temporary .koad file and load it through the
   // existing KoverArtist Disc loader.
   QTemporaryFile temp(QDir::tempPath() + "/koverartist-dvd-XXXXXX.koad");
   temp.setAutoRemove(true);

   if (!temp.open())
   {
      KMessageBox::error(this,
         i18n("Could not create the temporary DVD project."));
      return;
   }

   QByteArray xml =
      "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n"
      "<!DOCTYPE koverartist_disc>\n"
      "<KoverArtistDisc creator=\"KoverArtist\" version=\"" KOA_QUOTE(VERSION) "\">\n"
      "  <Disc>\n";

   xml += "    <Title>" + dvdTitle.toUtf8() + "</Title>\n";
   xml += "    <Entry>" + filmEntry.toUtf8() + "</Entry>\n";
   xml += "  </Disc>\n"
          "</KoverArtistDisc>\n";

   if (temp.write(xml) != xml.size())
   {
      KMessageBox::error(this,
         i18n("Could not write the temporary DVD project."));
      return;
   }

   temp.flush();

   KUrl url = KUrl::fromLocalFile(temp.fileName());

   if (!disc.isEmpty())
      disc = KoverArtist::Disc();

   if (!discImport(disc, url))
      return;

   disc.setTitle(dvdTitle);
   mProject.setTitle(dvdTitle);
   mTabProject->updateContents();
   changeCaption();
   modified();
   updateContents();
   switchToTab(mTabIdDisc);
}

void MainWindow::discImport()
{
   int id = mIdActiveDisc;
   if (id<0) id = 0;
   KoverArtist::Disc& disc = mProject.disc(id);

   if (!disc.isEmpty() && !confirmDiscNotEmpty(id))
      return;

   if (!disc.isEmpty()) disc = KoverArtist::Disc();
   mProject.imgFront() = KoverArtist::Image();
   mProject.imgBack() = KoverArtist::Image();

   QString filter =
      i18n("KoverArtist Discs (*.koad);;"
           "KinoArtist Projects (*.kiap);;"
           "KMediaFactory Projects (*.kmf);;"
           "Text Files (*.txt);;"
           "All Files (*)");

   QString fileName = QFileDialog::getOpenFileName(
      this,
      i18n("Import Disc")+" - KoverArtist",
      QString(),
      filter);

   if (fileName.isEmpty()) return;

   KUrl url = KUrl::fromLocalFile(fileName);

   if (!discImport(disc, url)) return;

   // Beim Disc-Import den Disc-Titel auch als Projekttitel übernehmen.
   if (!disc.title().isEmpty())
   {
      mProject.setTitle(disc.title());
      mTabProject->updateContents();
      changeCaption();
   }

   // Load the cover images belonging to this disc.
   mProject.imgFront() = KoverArtist::Image();
   mProject.imgBack() = KoverArtist::Image();

   int num = disc.snapShots().count();

   if (num > 0 && !disc.snapShots()[0].isEmpty())
      mProject.imgFront().load(disc.snapShots()[0]);

   if (num > 1 && !disc.snapShots()[1].isEmpty())
      mProject.imgBack().load(disc.snapShots()[1]);

   mActions["discImportCddb"]->setEnabled(true);
   modified();
   updateContents();
   updatePreviewBack();
}


bool MainWindow::discImport(KoverArtist::Disc& aDisc, const KUrl& aUrl)
{
   QString fileName;
   bool ok = false;

   if (aUrl.isLocalFile()) fileName = aUrl.path();
   else
   {
      if (!KIO::NetAccess::download(aUrl, fileName, this))
      {
         KMessageBox::error(this, KIO::NetAccess::lastErrorString());
         return false;
      }
   }

   QFileInfo fi(fileName);
   if (fi.exists() && fi.isReadable() && !fi.isDir())
   {
      ok = aDisc.loadFile(fileName);
   }
   else
   {
      KMessageBox::error(this, KIO::NetAccess::lastErrorString());
   }

   if (!aUrl.isLocalFile())
      KIO::NetAccess::removeTempFile(fileName);

   return ok;
}


void MainWindow::discExport()
{
   QString filter = QString("*.koad|%1\n*.txt|%2")
      .arg(i18n("KoverArtist Discs"))
      .arg(i18n("Text Files"));

   KUrl url = KFileDialog::getSaveUrl(KUrl(), filter, this,
                                      i18n("Export disc")+" - KoverArtist");
   if (url.isEmpty()) return;

   int id = mIdActiveDisc;
   if (id<0) id = 0;
   KoverArtist::Disc& disc = mProject.disc(id);

   discExport(disc, url);
}


bool MainWindow::discExport(const KoverArtist::Disc& aDisc, const KUrl& aUrl)
{
   QString filename;
   KTemporaryFile tempFile;
   tempFile.setAutoRemove(true);

   if (aUrl.isLocalFile()) filename = aUrl.path();
   else filename = tempFile.fileName();

   if (!aDisc.saveFile(filename)) return false;

   if (!aUrl.isLocalFile())
   {
      if (!KIO::NetAccess::upload(filename, aUrl, this))
         KMessageBox::error(this, KIO::NetAccess::lastErrorString());
   }

   return true;
}


void MainWindow::searchCoverImages()
{
   QString search;

   if (mIdActiveDisc >= 0 && mIdActiveDisc < mProject.count())
   {
      const KoverArtist::Disc& disc = mProject.disc(mIdActiveDisc);
      search = disc.title();
   }
   else
   {
      search = mProject.title() + ' ' + mProject.subTitle();
   }
   search = search.trimmed();
   search.replace(' ', '+');

   if (search.isEmpty())
   {
      KMessageBox::error(this, i18n("Please set a title and try again."));
      mTabProject->setFocusTitle();
      mTabBar->setCurrentIndex(mTabIdProject);
      return;
   }

   KMessageBox::information(this,
         i18n("The cover search is performed by querying an "
         "internet search engine for images, using the "
         "title and subtitle as keywords. You can then "
         "drag&drop the selected image(s) from the browser "
         "into the KoverArtist window."),
         i18n("Search For Cover Images")+" - KoverArtist",
         "search_cover_images", 0);

   system("xdg-open '" + KoverArtist::Settings::instance()->coverImageSearchUrl.arg(search).toLocal8Bit() + "'");

   changeStatusbar(i18n("Starting external browser..."));
}


#if 0
void MainWindow::numDiscsChanged()
{
   int i, idx, tabs = mTabBar->count();

   int numDiscs = mProject.count();
   mEdtNumDiscs->setText(QString("%1").arg(numDiscs));

   while (tabs-mNumTabsNoDisc > numDiscs)
      mTabBar->removeTab(--tabs);

   while (tabs-mNumTabsNoDisc < numDiscs)
   {
      idx = ++tabs - mNumTabsNoDisc;
//       mTabBar->addTab(new QTab(BarIconSet("cd"), QString("%1").arg(idx)));
      mTabBar->addTab(QString("%1").arg(idx));
   }

   // Set identifers of the other tabs
   mTabBar->tabAt(0)->setIdentifier(mTabStack->id(mBaseProject));
   mTabBar->tabAt(1)->setIdentifier(mTabStack->id(mBaseOptions));

   // Set identifers of the disc tabs
   tabs = mTabBar->count();
   for (i=mNumTabsNoDisc,idx=KOA_TABID_DISC; i<tabs; ++i,++idx)
      mTabBar->tabAt(i)->setIdentifier(idx);

   mActions["discImportCddb"]->setEnabled(true);
   modified();
   updateContents();
   updateDiscFromProject();
}


void MainWindow::slotDiscsInc()
{
   int num = mProject.count()+1;
   if (num<=999)
   {
      mProject.resize(num);
      updateDiscsTabBar();
   mActions["discImportCddb"]->setEnabled(true);
      modified();
   updateContents();
   }
}


void MainWindow::slotDiscsDec()
{
   int num = mProject.count()-1;
   if (num>=1)
   {
      mProject.resize(num);
      updateDiscsTabBar();
   mActions["discImportCddb"]->setEnabled(true);
      modified();
   updateContents();
   }
}


void MainWindow::slotDiscsEdited()
{
   int num = mEdtNumDiscs->text().toInt();
   if (num<1) num = 1;
   else if (num>999) num = 999;
   if (num!=mProject.count())
   {
      mProject.resize(num);
      updateDiscsTabBar();
   mActions["discImportCddb"]->setEnabled(true);
      modified();
   updateContents();
   }
}
#endif


void MainWindow::switchToTab(int aId)
{
   bool discActive = false;

   if (aId >= mTabIdDisc)
   {
      discActive = true;
      mIdActiveDisc = aId - mTabIdDisc;
      mRender->setActiveDisc(mIdActiveDisc);

      if (mIdActiveDisc >= mProject.count())
      {
         mTabDisc->setDisc(NULL);
      }
      else
      {
         KoverArtist::Disc& disc = mProject.disc(mIdActiveDisc);

         // Only reload the stored cover snapshots when switching to
         // a different disc. When returning from Options to the same
         // disc, keep the currently selected cover images.
         if (mTabDisc->disc() != &disc)
         {
            mProject.imgFront() = KoverArtist::Image();
            mProject.imgBack() = KoverArtist::Image();

            if (disc.snapShots().count() > 0 &&
                !disc.snapShots()[0].isEmpty())
               mProject.imgFront().load(disc.snapShots()[0]);

            if (disc.snapShots().count() > 1 &&
                !disc.snapShots()[1].isEmpty())
               mProject.imgBack().load(disc.snapShots()[1]);
         }

         mTabDisc->setDisc(&disc);

         updatePreviewFront();
         updatePreviewBack();
      }

      if (mProject.count() > 0) mIdActiveDisc = 0;
      mStkSide->setCurrentIndex(mTabIdDisc);
      changeCaption();
   }
   else
   {
      mIdActiveDisc = 0;
      mStkSide->setCurrentIndex(aId);

      if (aId == mTabIdProject)
         mTabProject->updateContents();
   }

   mActions["discClear"]->setEnabled(mProject.count() > 0);
   mActions["discDelete"]->setEnabled(discActive && mProject.count()>1);
   mActions["discFront"]->setEnabled(discActive && mIdActiveDisc>0);
   mActions["discBack"]->setEnabled(discActive && mIdActiveDisc<mProject.count()-1);
   mActions["discImport"]->setEnabled(true);
#ifdef ENABLE_AUDIOCD
   mActions["discImportCddb"]->setEnabled(true);
#endif /*ENABLE_AUDIOCD*/
   mActions["discExport"]->setEnabled(discActive);
}


void MainWindow::settings()
{
   KoverArtistPreferences dlg;
   if (dlg.exec())
   {
      // redo your settings
   }
}


void MainWindow::changeStatusbar(const QString& text)
{
   // display the text on the statusbar
   logInfo(text);
   statusBar()->showMessage(text, 5000);
}


void MainWindow::changeCaption(const QString& text)
{
   bool mod = mProject.isModified();
   QString str = text.isNull() ? mProject.url().fileName() : text;
   if (str.isEmpty()) str = i18n("unnamed.koap");

   // TODO set caption
//    setCaption(kapp->makeStdCaption(str, true, mod));

   mActions["fileSave"]->setEnabled(mod);
   mActions["fileRevert"]->setEnabled(mProject.url().isValid());
}


void MainWindow::scheduleUpdatePreview(int aTmout)
{
   if (aTmout<=0) aTmout = 250;
//    logDebug(QString("scheduleUpdatePreview %1 msec").arg(aTmout));

   if (mRendering) mRender->abortRendering();
   mTmrUpdate->stop();
   mTmrUpdate->start(aTmout);
}


void MainWindow::updatePreview(int aTmout)
{
   mUpdPreviewFront = true;
   mUpdPreviewBack = true;
   scheduleUpdatePreview(aTmout);
}


void MainWindow::updatePreviewFront(int aTmout)
{
   mUpdPreviewFront = true;
   scheduleUpdatePreview(aTmout);
}


void MainWindow::updatePreviewBack(int aTmout)
{
   mUpdPreviewBack = true;
   scheduleUpdatePreview(aTmout);
}


void MainWindow::updatePreviewNow()
{
   mUpdPreviewFront = true;
   mUpdPreviewBack = true;
   logDebug("updatePreviewNow");
   updatePreviewTimeout();
}


void MainWindow::updatePreviewTimeout()
{
   if (!updatesEnabled() || (!mUpdPreviewFront && !mUpdPreviewBack))
      return;

   if (mRendering)
   {
      scheduleUpdatePreview();
      return;
   }

   mRendering = true;
   qApp->setOverrideCursor(Qt::BusyCursor);

   logDebug("Updating preview");

   int wp = mPreview->contentsRect().width()-4;
   int hp = mPreview->contentsRect().height()-4;

   if (mPixPreview.width()!=wp || mPixPreview.height()!=hp)
   {
      mPixPreview = QPixmap(wp, hp);
      mUpdPreviewFront = true;
      mUpdPreviewBack = true;
   }

   if (mUpdPreviewFront && mUpdPreviewBack)
      mPixPreview.fill(mPreview->palette().color(QPalette::Background));

   mRender->setEnabledFront(mUpdPreviewFront);
   mRender->setEnabledBack(mUpdPreviewBack);

   mRender->render(&mPixPreview, true);
   mPreview->setPixmap(mPixPreview);

   qApp->restoreOverrideCursor();
   mUpdPreviewFront = false;
   mUpdPreviewBack = false;
   mRendering = false;

   if (mTmrUpdate->isActive())
   {
      mTmrUpdate->stop();
      mTmrUpdate->start(500);
   }
}


void MainWindow::redisplay()
{
   updateContents();
   updatePreviewNow();
}
