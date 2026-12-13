#
/*
 *    Copyright (C)  2015 .. 2026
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

#include        <QDateTime>
#include	"radio.h"

#include	"ewsWindow.h"

#include	"settings-handler.h"
#include	"distances.h"

	ewsWindow::ewsWindow (RadioInterface *theCaller, QSettings *s):
	                                            superFrame (nullptr) {
//
	dabSettings	= s;
	titleLabel	= new QLabel;
	titleLabel	-> setAlignment (Qt::AlignCenter);
	titleLabel	-> setText ("<b>Emergency Warning</b>");

	m1_Label	= new QLabel;
	m1_Label	-> setText ("Emergency Warning");
	m2_Label	= new QLabel;
	m3_Label	= new QLabel;
	m4_Label	= new QLabel;
	m5_Label	= new QLabel;
	m6_Label	= new QLabel;
////////////////////////////////////////////////////////////////////////////
	connect (this, &superFrame::frameClosed,
	         theCaller, &RadioInterface::ewsWindow_closed);
////////////////////////////////////////////////////////////////////////////
//	build up the layout
///////////////////////////////////////////////////////////////////////////
	frame_1		= new QFrame;
	QVBoxLayout	*V1 = new QVBoxLayout;
	V1		-> addWidget (titleLabel);
	V1		-> addWidget (m1_Label);
	V1		-> addWidget (m2_Label);
	V1		-> addWidget (m3_Label);
	V1		-> addWidget (m4_Label);
	V1		-> addWidget (m6_Label);
	V1		-> addWidget (m5_Label);
	this	-> setLayout (V1);
	show ();
}

	ewsWindow::~ewsWindow () {
	hide ();
}

void	ewsWindow::update	(const QString &serviceName,
	                         int stage, Complex loc) {
	m1_Label	-> setText ("An emergency warning is issued, ");
	m2_Label	-> setText ("therefore, we switched to " + serviceName);
	if (stage == 3)
	   m3_Label	-> setText ("emergency is critical\n");
	QString m4	= "Location (" + QString::number (real (loc)) +
	                                 ", " +
	                                 QString::number (imag (loc)) + ")";

	m4_Label	-> setText (m4);
	position home;
	home. latitude	= value_f (dabSettings, MAP_HANDLING,
                                                HOME_LATITUDE, 52.22f);
        home. longitude =
                         value_f (dabSettings, MAP_HANDLING,  
                                                HOME_LONGITUDE, 4.54f);
	position target;
	target. latitude	= real (loc);
	target. longitude	= imag (loc);
	float theDistance	= distance (home, target);
	float azimut		= corner  (home, target);
	fprintf (stderr, "Distance %f, azimut %f\n", theDistance, azimut);
	QString m5	= "Distance to home " +
	                  QString::number (theDistance) +
	                  "  Azimut " +
	                  QString::number (azimut);
	m5_Label	-> setText (m5);
	m6_Label	-> setText ("that service contains audio telling about the emergency");
}

