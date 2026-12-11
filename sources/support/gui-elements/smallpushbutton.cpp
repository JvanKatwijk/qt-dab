#
/*
 *    Copyright (C) 2026
 *    Jan van Katwijk (J.vanKatwijk@gmail.com)
 *    Lazy Chair Computing
 *
 *    This file is part of the Qt-DAB
 *    Qt-DAB is free software; you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation; either version 2 of the License, or
 *    (at your option) any later version.
 *
 *    Qt-DAB is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 *
 *    You should have received a copy of the GNU General Public License
 *    along with Qt-DAB; if not, write to the Free Software
 *    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */
#include "smallpushbutton.h"
#include	<QMouseEvent>

	smallPushButton::smallPushButton (QWidget *parent):
	                                  QPushButton (parent) {
QSize	temp = QPushButton::sizeHint ();
//	setFixedSize (temp. rheight (), temp. rheight ());
	setFixedSize (30, 30);
	setStyleSheet ("padding: 0px");
}

	smallPushButton::~smallPushButton () {}


QSize	smallPushButton::minimumSizeHint () const {
	return QSize (30, 30);
}

QSize	smallPushButton::sizeHint ()const {
QSize	temp = QPushButton::sizeHint ();
//	return QSize (1 * temp. rwidth () / 4, temp. rheight ());
//	return QSize (1 * temp. rwidth () / 4, 7 * temp. rheight () / 8);
	return QSize (30, 30);
}

void	smallPushButton::mousePressEvent (QMouseEvent *e) {
	if (e -> button () == Qt::RightButton) {
	   emit rightClicked ();
	}
	else
	if (e -> type () == QEvent::MouseButtonDblClick)
	   emit doubleClicked ();
	else
	   emit clicked ();
}


