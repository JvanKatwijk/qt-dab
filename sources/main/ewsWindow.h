#
/*
 *    Copyright (C)  2015 .. 2025
 *    Jan van Katwijk (J.vanKatwijk@gmail.com)
 *    Lazy Chair Computing
 *
 *    This file is part of the Qt-DAB 
 *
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

#pragma once

#include	<QSettings>
#include	<QString>
#include	<QLabel>
#include	<QTextEdit>
#include	<QVBoxLayout>
#include	"super-frame.h"
#include	"dab-constants.h"

class	RadioInterface;

class	ewsWindow:public superFrame {
Q_OBJECT
public:
	ewsWindow	(RadioInterface *, QSettings *);
	~ewsWindow	();
void	update		(const QString &, int, Complex);
private:

	RadioInterface	*mr;
	QSettings	*dabSettings;
	QLabel		*titleLabel;
	QLabel		*m1_Label;
	QLabel		*m2_Label;
	QLabel		*m3_Label;
	QLabel		*m4_Label;
	QLabel		*m5_Label;
	QLabel		*m6_Label;
	QVBoxLayout	*theLayout;
	QFrame		*frame_1;
};


