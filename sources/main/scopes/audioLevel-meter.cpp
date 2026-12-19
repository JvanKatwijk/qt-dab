#
/*
 *    Copyright (C)  2016 .. 2026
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
//
//	Google is your friend, a simple audioLevel meter
#include	<QWidget>
#include	<QPainter>
#include	"audioLevel-meter.h"

	audioLevel::audioLevel (QWidget *parent):
	                                      QWidget(parent) {
	resize (6, 200);
}

//
//	Qt-DAB sends db values, the lowest app -80 db
void 	audioLevel::setLevel (qreal level) {
	level = (level + 90) / 100;
        m_level = qBound (0.0f, level, 1.0f);
        update (); // Triggers paintEvent
}

void	audioLevel::paintEvent (QPaintEvent *) {
        QPainter painter (this);
        painter. fillRect (rect(), Qt::black);

        int barHeight = static_cast<int> (height () * m_level);
        QRect barRect (0, height() - barHeight, width (), barHeight);

        QLinearGradient gradient (0, height(), 0, 0);
        gradient.setColorAt (0.0,  Qt::green);
        gradient.setColorAt (0.75, Qt::yellow);
        gradient.setColorAt (1.0,  Qt::red);

        painter.fillRect(barRect, gradient);
}
