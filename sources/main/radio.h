#
/*
 *    Copyright (C) 2016 .. 2025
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

#include	"dab-constants.h"
#include	<QMainWindow>
#include	<QStringList>
#include	<QScrollArea>
#include	<QStandardItemModel>
#include	<QDomDocument>
#ifdef	_SEND_DATAGRAM_
#include	<QUdpSocket>
#endif
#include	<QVector>
#include	<QComboBox>
#include	<QByteArray>
#include	<QLabel>
#include	<QTimer>
#include	"ui_dabradio-6.h"
#include	"ringbuffer.h"
#include	"process-params.h"
#include	"converter-48000.h"
#include	"dl-cache.h"
#include	"content-table.h"
#include	"dxDisplay.h"
#include	"process-monitor.h"
#include	<memory>
#include	<mutex>
#include	"udp-broadcaster.h"
#include	"scan-handler.h"
#include	"epg-compiler.h"
#include	"xml-extractor.h"

#include	"audio-selector.h"
#include	"device-chooser.h"
#include	"device-handler.h"
#include	"display-widget.h"
#include	"snr-viewer.h"

#include	"audioLevel-meter.h"
#include	"time-table.h"
#include	"findfilenames.h"

#include	"scheduler.h"

#include	"http-handler.h"
#include	"tii-mapper.h"

#include	"config-handler.h"
#include	"logger.h"
#include	"errorlog.h"

#include	"frontend-handler.h"

#include	<QScopedPointer>
#include	"journaline-datahandler.h"
#include	"ewsWindow.h"

class	serviceViewer;
class	copyrightText;

class	AudioLevel;

typedef struct {
	uint32_t serviceId;
	std::vector<multimediaElement> elements;
} mmDescriptor;

class	dumpDisplay;
class	QSettings;
class	ofdmHandler;
class	deviceHandler;
class	audioPlayer;
class	common_fft;
class	timeTableControl;
class	audioDisplay;
#ifdef	HAVE_PLUTO_RXTX
class	dabStreamer;
#endif

class	techWindow;
class	configHandler;

#define DECODER_1    0100
#define DECODER_2    0200
#define DECODER_3    0300
#define DECODER_4    0400
#define DECODER_5    0500
#define DECODER_6    0600


#define	SPECTRUM_BUTTON		QString ("spectrumButton")
#define	CONFIG_BUTTON		QString ("configButton")
#define	HTTP_BUTTON		QString ("httpButton")
#define SCAN_BUTTON		QString ("scanButton")   
#define	SCHEDULE_BUTTON		QString ("scheduleButton")
#define	AUDIOSELECT_BUTTON	QString ("audioSelectButton")
#define ETI_BUTTON              QString ("etiButton")   
#define DEVICEWIDGET_BUTTON	QString ("devicewidgetButton")   

/*
 *	The main gui object. It inherits from
 *	QWidget and the generated form
 */

//
//	A dabService is a desxcription of a running service,
//	either primary or secondary
class dabService {
public:
	QString		channel;
	QString		serviceName;
	uint32_t	SId;
	uint8_t		SCIds;
	int		subChId;
	bool		isValid;
	bool		isAudio;
	uint8_t		ASCTy;		// only for audio
	FILE		*fd;
	FILE		*frameDumper;
	bool		runsBackground;
	udpBroadcaster	*dataServer;
	std::vector<uint32_t>	fmFrequencies;
	dabService () {
	   channel	= "";
	   serviceName	= "";
	   SId		= 0;
	   subChId	= 77;
	   isValid	= false;
	   isAudio	= false;
	   fd		= nullptr;
	   ASCTy	= 0;
	   frameDumper	= nullptr;
	   runsBackground = false;
	   dataServer	= nullptr;
	}
	~dabService	() {
	}
};

struct	theTime {
	int	year;
	int	month;
	int	day;
	int	hour;
	int	minute;
	int	second;
};

//	The channel descriptor is supposed to
//	contain all data related to the currently selected channel

class	channelDescriptor {
public:
	channelDescriptor () {
	cleanChannel ();
}
	~channelDescriptor () {
}
//
	QDate		theDate;
//	static channel info
	QString		channelName;
	uint32_t	Eid;
	QString		ensembleName;
	QString		countryName;
	int		tunedFrequency;
	int		nrServices;	// measured
	bool		realChannel;	// false if file input
	bool		hasEcc;
	uint8_t		eccByte;
	int		lto;
	int		internatTable;

//	info on the transmitters seen
	int		nrTransmitters;
	std::vector<transmitter>	transmitters;
	QString		strongestTransmitter;
	position	targetPos;
	int8_t		mainId;
	int8_t		subId;
	float		height;
	float		distance;
	float		azimuth;
	int		snr;

//	info on services
	dabService	currentService;
	bool		audioActive;
	bool		etiActive;	//
	bool		announcing;
	std::vector<dabService> runningTasks;
	std::vector<mmDescriptor>servicePictures;
//
//	info on ews
	bool		ewsOn;
	void	cleanChannel () {
	   transmitters. resize (0);
	   servicePictures. resize (0);
	   runningTasks. resize (0);
	   realChannel		= true;
	   nrServices		= 0;
	   tunedFrequency	= -1;
	   ensembleName		=  "";
	   nrTransmitters	= 0;
	   countryName		= "";
	   hasEcc		= false;
	   Eid			= 0;
	   targetPos		= position {0, 0};
	   mainId		= -1;
	   subId		= -1;
	   strongestTransmitter	= "";
	   snr			= 0;
	   announcing		= false;
	   height		= -1;
	   distance		= -1;
	   audioActive	 	= false;
	   ewsOn		= false;
	}
};

class RadioInterface: public QWidget, private Ui_dabradio {
Q_OBJECT
public:
		RadioInterface		(QSettings	*,
	                                 const QString	&,	//freqExt
	                                 const QString	&,	//schedule
	                                 const QString	&,	//tiiFile
	                                 int32_t	clockPort,
	                                 int,
	                                 QWidget	*parent = nullptr);
		~RadioInterface		();

	bool	channelOn		();
	bool	devScopeOn		();
	int	get_serviceOrder	();
	void	handle_rightClick	(const QString &s);

protected:
	bool			eventFilter (QObject *obj, QEvent *event);
	void			focusInEvent (QFocusEvent *);
private:
	FILE			*dlTextFile;
	RingBuffer<Complex>	theSpectrumBuffer;
	RingBuffer<Complex>	theIQBuffer;
	RingBuffer<Complex>	theTIIBuffer;
	RingBuffer<Complex>	theNULLBuffer;
	RingBuffer<Complex>	theChannelBuffer;
	RingBuffer<float>	theSNRBuffer;
	RingBuffer<float>	theResponseBuffer;
	RingBuffer<uint8_t>	theFrameBuffer;
	RingBuffer<uint8_t>	theDataBuffer;
	RingBuffer<std::complex<int16_t>>	theAudioBuffer;
	RingBuffer<float>	stdDevBuffer;
	RingBuffer<DABFLOAT>	carrierBuffer;
	uint8_t			cpuSupport;
	displayWidget		theNewDisplay;
	snrViewer		theSNRViewer;
	dlCache			theDLCache;
	findfileNames		theFilenameFinder;
	Scheduler		theScheduler;
	RingBuffer<std::complex<int16_t>>	theTechData;
	converter_48000		theAudioConverter;

	errorLogger		theErrorLogger;
	deviceChooser		theDeviceChooser;
	dxDisplay		theDXDisplay;
	processMonitor		theProcessMonitor;
	logger			theLogger;
	scanHandler		theSCANHandler;
	tiiMapper		theTIIProcessor;
	xmlExtractor		theXmlExtractor;
	epgCompiler		theEpgCompiler;
	audioSelector		streamOutSelector;
//	end of variables that are initalized

	bool			utc_on;
	serviceViewer			*newServices;
	configHandler			*theConfigHandler;
	techWindow			*theTechWindow;
	frontendHandler			*theFrontendHandler;
	deviceHandler			*theDeviceHandler;
	journaline_dataHandler		*journalineHandler;
	httpHandler			*mapViewer;
	contentTable			*theContentTable;
	contentTable			*theScanTable;
	copyrightText			*thecopyrightLabel;
	QScopedPointer<ewsWindow>	ewsWindow_p;
	QSettings			*theQSettings;
#ifdef	HAVE_PLUTO_RXTX
	dabStreamer			*theDabStreamer;
#endif
	audioPlayer			*theAudioPlayer;
	timeTableHandler	* timeTable;
//
	int			fetchApproach		();
	void			connectGUI		();
	void			disconnectGUI		();
	void			cleanScreen		();
//	void			setChannelButton	(int);
	void			set_Colors		();
	void			setButtonColors		(QPushButton *,
	                                                 const QString &);
	void			displaySlide		(const QPixmap &,	
	                                                 const QString &t = "");
	deviceHandler		*createDevice		(const QString &);

	QString			convertTime		(int, int, int,
	                                                      int, int);
	QString			convertTime		(struct theTime &);

	bool			autoStart_http		();
	bool			start_etiHandler	(const QString &);
	void			stop_etiHandler		();
	void			startAudioservice	(audiodata &);
	void			startAudioDumping	();
	void			stopAudioDumping	();
	void			scheduledAudioDumping	();
	void			scheduledDLTextDumping	();
	void			scheduledFICDumping	();
	void			startSourceDumping	();
	void			stopSourceDumping	();
	void			startFrameDumping	();
	void			stopFrameDumping	();
	void			scheduled_frameDumping	(const QString &);
	void			startChannel		(const QString &,
	                                                 const QString firstService = "");
	void			stopChannel		();
	void			stopService		(dabService &);
	void			startService		(const QString &s);
	void			start_epgService	(packetdata &);
	void			scheduleSelect		(const QString &s);


	void			saveMOTObject		(QByteArray &,
	                                                 int,
	                                                 QString &);
	void			saveMOTtext		(QByteArray &, int,
	                                                 const QString &);
	void			showMOTlabel		(QByteArray &, int,
	                                                 const QString &,
	                                                 int,
	                                                 uint32_t);
	QString			slidePath		(bool, uint32_t,
	                                                   const QString &);
	void			stopMuting		();
	void			setPeakLevel	(const std::vector<float> &);
	QString			createTIILabel	(const transmitter &);
	void			addtoLogFile	(const transmitter &);
	void			removeFromList	(uint8_t, uint8_t);
	transmitter		*inList		(uint8_t, uint8_t);

//	short hands
	void                    newChannelIndex        (int);

//	scan functions
	void			startScan_to_data	();
	void			startScan_single	();
	void			startScan_continuous	();
	void			nextFor_scan_to_data	();
	void			nextFor_scan_single	();
	void			nextFor_scan_continuous	();
	void			stopScan_to_data	();
	void			stopScan_single	();
	void			stopScan_continuous	();
	QString			buildHeadLine		();
	QString			build_kop		();
	QString			build_cont_addLine	(const transmitter &);
	QString		        build_transmitterLine	(const transmitter &);

	void			show_for_single_scan	();
	void			show_for_continuous	();

//	ews memory
	int			prevStage;
//	EPG extraction
	void			process_epgData 	(const QString &,
                                                 	const QByteArray &);

	void			extractServiceInformation (const QDomDocument &,
	                                                      uint32_t, bool);
	void			saveServiceInfo		(const QDomDocument &, 
	                                                      uint32_t);
	bool			process_ensemble 	(const QDomElement &,	                                                              uint32_t);
	int			processService		(const QDomElement &);

	void			read_pictureMappings	(uint32_t);
	QString			findPicture		(uint32_t SId,
	                                                 const QString &url);
	QString			findPictureInCache	(uint32_t, uint32_t);
	bool			get_serviceLogo		(QPixmap &, uint32_t);

	QString			extractName		(const QString &);

	QString			background_audioName	(const audiodata &);
//
//	announcements
	QPixmap			fetchAnnouncement 	(int id);
	void			announcement_start	(uint16_t, uint16_t);	
	void			announcement_stop	(uint16_t);
//
//	key events for setting focus to windows
	bool			handle_keyEvent		(int);

	int			journalineKey;

	timeTableControl	*theControl;

	bool			etiActivated;
	std::atomic<bool>	running;
//	Since the local position does not depend on the channel selected
//	the local position is not stored in the channel data
	position		localPos;
	dabService		nextService;
	std::vector<QPixmap>	strengthLabels;
	processParams		globals;
	QString			SystemVersion;
	QString			version;
	int			fmFrequency;
	channelDescriptor	channel;
	int16_t			tii_delay;
//	int32_t			dataPort;
	bool			stereoSetting;
	bool			dxMode;
//
	QString			labelStyle;
	QTimer			pauzeTimer;
	QTimer			theTimer;
	QTimer			startTimer;
	QTimer			updateCheck_timer;
	QTimer			announcement_timer;
	bool			stillWaiting;
	QString			path_for_files;
	QString			path_for_serviceLists;
	QString			path_for_epg;
	QString			path_for_slides;
	QString			path_for_eti;

	AudioLevel		*levelMeter;
#ifdef	_SEND_DATAGRAM_
	QUdpSocket		dataOut_socket;
	QString			ipAddress;
	int32_t			port;
#endif
	dumpDisplay		*dumpDisplay_p;
	dumpDisplay		*etiDisplay_p;
	bool			audioDumping;

	QTimer			displayTimer;
	QTimer			channelTimer;
	QTimer			presetTimer;
	QTimer			muteTimer;
//	void			write_servicePictures	(uint32_t);
	int			muteDelay;
	int32_t			numberofSeconds;

	struct theTime		localTime;
	struct theTime		UTC;

	int			audioVolume;
	size_t			previous_idle_time;
	size_t			previous_total_time;

	float			peakLeftDamped;
	float			peakRightDamped;
	int			audioTeller;
	int			pauzeSlideTeller;

	FILE			*ficDumpPointer;

	std::mutex		locker;
	std::mutex		mapHandler_locker;
	void			setSoundLabel		(bool);

	void			localSelect_SS		(const QString &,
	                                                 const QString &);
	void			enable_scheduler	(bool);
	Complex			computeLoc		(const QString &);

//
public slots:
//	signals from the configuration window
	void			startDirect			();
	void			copyrightText_closed		();
	void			ewsWindow_closed		();
	void			handle_tiiThreshold		(int);
	void			handle_tiiCollisions		(int);
	void			handle_activeServices		();
	void			set_dcRemoval			(bool);
	void			set_iqBalance			(bool);
	void			set_latitude			(float);
	void			set_longitude			(float);
	void			handle_httpPort			(int);
	void			set_tpegPort			(int);

	void			selectDecoder			(int);
	void			set_transmitters_local		(bool);
	void			handle_scheduleButton		();
	void			handle_devicewidgetButton	();
	void			handle_dlText			(bool);
	void			handle_loadTable		();
	void			handle_correlationSelector	(const QString &);
	void			handle_etiButton		();
	void			set_streamSelector		(const QString &, int);

	void			handleFontSizeSelect		(int);
	void			handleFontSelect		();
	void			handleFontColorSelect		();
//	connected in the Radio, coming from the config handler
	void			handle_configFrame_closed	();
	void			signal_dataTracer		(bool);
	void			timeTableFrame_closed		();

//	signals from the displayWidget
	void			viewCarriers		(uint8_t);

//	signals from ensemblehandler
	void			localSelect		(const QString &c,
	                                                 const QString &s);
	void			handle_backgroundTask	(const QString &);
//
//	signals from ofdmHandler
	void			set_synced		(bool);
	void			set_sync_lost		();
	void			show_tiiData		(QVector<tiiData>,
	                                                 int);
	void			show_tii_spectrum       ();
	void			show_snr		(float);
	void			show_clock_error	(int);
	void			show_null		(uint32_t, int);
	void			show_channel		(uint32_t);
	void			show_Corrector		(int, float);
//
//	signals from ofdmDecoder
	void			showIQ			(uint32_t);
	void			show_quality		(float, float, float);
	void			show_stdDev		(uint32_t);
	void			show_carriers		(int, int);
//
//	signal for process monitor
	void			handle_clickRequest	(const QString &);
//
//	signals from fic-handler
	void			show_ficQuality		(int, int);
	void			show_ficBER		(float);

//	signals from fib-decoder
	void			handle_FIG00		();
	void			handle_FIG09		(int, uint8_t, uint8_t);
	void			handle_FIG010		(int, int, int,
	                                                 int, int,
	                                                 int, int, int, int);
	void			handle_FIG019		(uint16_t, int);
	void			handle_FIG021		(uint16_t, uint32_t);
	void			handle_FIG10		(const QString &,
	                                                            uint16_t);
	void			handle_FIG11		(const QString &,
	                                                     uint32_t);
	void			handle_FIG14		(const QString &,
	                                                     uint32_t, uint8_t);
	void			handle_FIG15		(const QString &, 
	                                                     uint32_t);
	                                                 
//	void			setFreqList		();
	void			tell_programType	(uint32_t, int);
	void			signal_ews		(uint8_t, uint8_t,
	                                                 uint8_t, uint8_t,
	                                                 const QString &);

//	signals from the techWindow
	void			handleAudiodumpButton 	();
	void			handleFramedumpButton	();
	void			handle_techFrame_closed		();

//	signals from theNewDisplay
	void			handle_iqSelector	();
	void			handle_newDisplayFrame_closed	();
	
//	signals from correlator
	void			showCorrelation		(uint32_t, int,
	                                                 QVector<int>);
//
//	signals from samplereader
	void			show_spectrum		(int);
	void			show_dcOffset		(float);

//	signals	from mscHandler
	void			nrActiveServices		(int);

//	signals from faad decoder/fdk-aac/mp2Processor
	void			newAudio		(uint32_t, int, bool, bool);

//	signals from mp2Processor/ mp4 processor
	void			show_frameErrors	(int);
	void			setStereo		(bool);
	void			newFrame		(uint32_t);

//	signals from mp4Processor
	void			show_rsErrors		(int);
	void			show_aacErrors		(int);
	void			show_rsCorrections	(int, int);
	void			crc_error		(bool);

//	signals from data-processor

//	signals from ip-datahandler
	void			sendDatagram		(uint32_t);

//	signals from journaline-controller
	void			startJournaline		(int);
	void			stopJournaline		(int);
	void			journalineData		(QByteArray, int);

//	signals from padHandler
	void			showLabel		(const QString &, int);
	void			show_mothandling	(bool);
	void			show_dl2		(uint8_t,
	                                                 uint8_t,
	                                                 const QString &);

//	signals from MOTObject
	void			handle_motObject	(QByteArray,
	                                                 QString,
	                                                 int, bool,
	                                                 uint32_t);

//	signals from tdc-dataHandler
	void			handle_frameOut		(int, const QByteArray,
	                                                 int32_t, uint8_t);
//	signals from httpHandler
	void			channelSignal		(const QString &);
	void			cleanUp_mapHandler	();
	void			http_terminate		();

//
//	signals from contentTable
	void			handle_contentSelector	(const QString &);

//	signals from Qt_Audio
	void			deviceListChanged		();

//	signals	from scanHandler
	void			startScanning		();
	void			stopScanning		();

//	signals	from scheduler
	void			scheduler_timeOut	(const QString &);
//
//	for the UpdateChecker
	void			process_updateCheck	(bool);
//
//	Local signals
	void			no_signal_found		();
	void			closeEvent		(QCloseEvent *event);

	void			showPeakLevel		(float, float);

	void			handle_deviceFrame_closed	();

	void			doStart			(const QString &);
	void			newDevice		(const QString &);
	void			show_changeLabel (const QStringList notInOld,
                                          	  const QStringList notInNew);
	void			check_newVersion	();
//
//	signals from the viewhandler
	void			handle_channelSelector	(const QString &);
	void			reduceButtons		(bool);


	void			handle_contentButton	();
	void			handle_dump		();
	void			handle_scanButton	();
private slots:
//	button and selectorhandlers
	void			handle_urlExtractor	();
	void			handle_configButton	();
	void			handle_httpButton	();
	void			handle_copyrightLabel	();
	void			handle_detailButton	();
	void			handle_spectrumButton	();
	void			handle_muteButton	();
	void			set_muteTime		();
	void			show_streamSelector     ();

	void			handle_folderButton	();
	void			devSL_visibility	();

	void			setVolume		(int);
	void			handle_snrLabel		();
	void			handle_distanceLabel	();

	void			handle_startTimeTable	();

	void			handle_utcSwitch	();
//
//
	void			TerminateProcess	();
	void			updateTimeDisplay	();
	void			channel_timeOut		();
	void			setPresetService	();
	void			muteButton_timeOut	();
	void			waitingToDelete		();
	void			show_pauzeSlide		();

	void			set_localTable		();

//
//	color handlers
	void			handle_labelColor	();
	void			color_spectrumButton	();
	void			color_configButton	();
	void			color_httpButton	();
	void			color_scanButton	();
	void			color_scheduleButton	();
	void			color_audioSelectButton	();
	void			color_etiButton		();
	void			color_devicewidgetButton		();
//
//	special timer
	void			handle_announcement_timeOut	();
};
