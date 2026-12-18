#
/*
 *    Copyright (C) 2013 .. 2025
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

#include	"ui_config-helper.h"
#include	<QWidget>
#include	<QString>
#include	<QStringList>
#include	<QPushButton>
#include	"findfilenames.h"
#include	"super-frame.h"
class		RadioInterface;
class		QSettings;
//
//	In this version, a separate config handler is introduced
//	that - as the name suggests - controls the configWidget

#define	BOTH_CHANNELS	1
#define	LEFT_CHANNEL	2
#define	RIGHT_CHANNEL	3

class	configHandler: public superFrame, public Ui_configWidget {
Q_OBJECT
public:
		configHandler		(RadioInterface *parent,
	                                 QSettings *settings);
		~configHandler		();

	findfileNames	theFilenameFinder;
	void	storePosition		();
	void	set_activeServices	(int);
	void	set_audioSystem_label	(const QString &);

	void	set_loadTable		(bool);
//	the value extractors
//	top
	int	get_serviceOrder	();
	int	switchDelayValue	();

	bool	ewsSelector_active	();
	bool	upload_selector_active	();
	bool	upload_active		();
	bool	closeDirect_active	();
	bool	epg2_active		();
	bool	onTop_active		();
	bool	localBrowserSelector_active	();
	bool	dumpmode_set		();

	
//	a few others
	void	showLoad		(float);
	void	set_closeDirect		(bool);

	void	enable_loadLib		();
	bool	get_audioServices_only	();
	bool	get_allTIISelector	();

	bool	get_dcRemovalSelector	();
	bool	get_iqBalanceSelector	();
	bool	get_saveTitles		();

	bool	check_correctPhase	();
	bool	get_saveSelection	();
	bool	get_loadSelection	();

	int	get_muteMode		();
	void	reset_loadSelection	();
private:
	RadioInterface	*myRadioInterface;
	QSettings	*dabSettings;
	bool		traceOn;
	int		serviceOrder;
	void		set_Colors		();
	void		set_buttonColors	(QPushButton *b,
	                                         const QString &buttonName);
	int		muteMode;
private slots:
//	
//	first the color setters
	void	color_fontButton	();
	void	color_fontColorButton	();
//	void	color_loadTableButton	();
//
	void	handle_orderAlfabetical		();
	void	handle_orderServiceIds		();
	void	handle_ordersubChannelIds	();

	void	handle_mapViewSelector		(int);
	void	handle_updateChecker		(int);

	void	handle_dlTextSelector		(int);
	void	handle_tiiThreshold		(int);
	void	handle_allTIISelector		(int);
	void	handle_switchDelaySetting	(int);

	void	handle_ewsSelector		(int);
	void	handle_upload_selector		(int);
	void	handle_dumpmodeSelector		(int);

	void	handle_auto_http		(int);

	void	handle_audioHandler		(int);
	void	handle_localBrowser		(int);
	void	handle_onTop			(int);

	void	handle_saveSlides		(int);
	void	handle_saveTitles		(int);

	void	handle_dcRemovalSelector	(int);
	void	handle_iqBalanceSelector	(int);
	void	handle_audioServices_only	(int);

	void	handle_decoderSelector		(const QString &s);
	void	handle_tiiCollisions		(int);
	void	handle_mouseClicked		();

	void	handle_loadSelection_selector	(int);
//	for the tracer
	void	handle_tracerButton		();
//	for handling mute modes
	void	handle_muteModeSelector		(const QString &);

signals:
	void	selectDecoder		(int);
	void	set_transmitters_local	(bool);

	void	set_dcRemoval		(bool);
	void	set_iqBalance		(bool);
	void	handle_fontSelect	();
	void	handle_fontColorSelect	();
	void	handle_fontSizeSelect	(int);

	void	set_serviceOrder	(int);
	void	process_tiiCollisions	(int);
	void	process_tiiFilter	(bool);

	void	process_tiiSelector	(bool);
	void	signal_dataTracer	(bool);

	void	handle_dlText		(bool);
};

