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

#include "preview.h"


Preview::Preview(QWidget* aParent, Qt::WindowFlags aFlags)
:Inherited(aParent, aFlags)
{
}


Preview::~Preview()
{
}


void Preview::resizeEvent(QResizeEvent* aEvent)
{
   Inherited::resizeEvent(aEvent);
   emit updateRequest();
}
