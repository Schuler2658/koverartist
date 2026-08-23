/*
   Copyright (C) 2008-2011 by Stefan Taferner <taferner@kde.org>

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, see <http://www.gnu.org/licenses/>.
*/

#include "utils.h"

#include <kiconloader.h>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QPixmap>

namespace KoverArtist
{

QIcon icon(const QString& aName)
{
   QPixmap iconPix =
      KIconLoader::global()->loadIcon(aName, KIconLoader::MainToolbar);

   if (!iconPix.isNull())
      return QIcon(iconPix);

   QString appDir = QCoreApplication::applicationDirPath();
   QStringList sizes;
   sizes << "48x48" << "32x32" << "22x22" << "16x16";

   foreach (const QString& size, sizes)
   {
      QString path =
         QDir(appDir).absoluteFilePath(
            "../share/icons/hicolor/" + size + "/actions/" +
            aName + ".png");

      if (QFileInfo(path).isFile())
      {
         QPixmap fallback(path);
         if (!fallback.isNull())
            return QIcon(fallback);
      }
   }

   return QIcon();
}

} //namespace
