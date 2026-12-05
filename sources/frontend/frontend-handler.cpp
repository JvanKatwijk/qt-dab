#
/*
 *    Copyright (C) 2024
 *    Jan van Katwijk (J.vanKatwijk@gmail.com)
 *    Lazy Chair Computing
 *
 *    This file is part of Qt-DAB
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
#
/*
 *	Based on user requests a secondary fromtend path for handling 
 *	eti files for inputr is added.
 *	In the original set up (Qt-DAB-6.3A) the processing of eti
 *	input was combined with the regular input.
 *	In the approach here, there is a complete separation between
 *	the eti processing and the raw sample processing.
 *	Both processors share an interface, given here
 */

#include	"frontend-handler.h"

		frontendHandler::frontendHandler	() {
	}

		frontendHandler::~frontendHandler	() {
	}

	void frontendHandler::start			() {
	}

	void frontendHandler::stop			() {
	}
//
//	Many functions only have effect with raw input
	void frontendHandler::startDumping		(const QString & a,
	                                                 int b, int c, 
	                                                 const QString d) {
	   (void)a; (void)b; (void)c; (void)d;
	}

	void frontendHandler::stopDumping		() {
	}

	bool frontendHandler::isDumping			() {
	   return false;
	}

	bool frontendHandler::startEtiGenerator		(const QString &a) {
	   (void)a;
	   return false;
	}

	void frontendHandler::stopEtiGenerator		() {
	}

	void frontendHandler::resetEtiGenerator		() {
	}

	void frontendHandler::setScanMode		(bool b) {
	   (void)b;
	}

	void frontendHandler::viewCarriers		(uint8_t x) {
	   (void)x;
	}

	void frontendHandler::setTIIThreshold		(int16_t x) {
	   (void)x;
	}

	void frontendHandler::setTIICollisions		(int x) {
	   (void)x;
	}

	int frontendHandler::freeSpace			() {
	   return -1;
	}

	void frontendHandler::startFicDump		(const QString &s) {
	}

	void frontendHandler::stopFicDump		() {
	}

	bool frontendHandler::ficDumping_on		() {
	   return false;
	}

	void frontendHandler::setFreqCorrelator		(uint8_t m) {
	   (void)m;
	}

	void frontendHandler::handleIQSelector		()	{
	}

	void frontendHandler::handleDecoderSelector	(int d)	{
	   (void)d;
	}

	void frontendHandler::setCorrelationOrder	(const QString &s) {
	}

	void frontendHandler::setDXMode			(bool b) {
	   (void)b;
	}

	void frontendHandler::set_dcRemoval		(bool b) {
	   (void)b;
	}

	void frontendHandler::set_iqBalance		(bool b) {
	   (void)b;
	}
//
//	other functions  make sense for both streams
	void frontendHandler::set_dataTracer		(bool b) {
	   (void)b;
	}

	bool frontendHandler::serviceRuns		(uint32_t SId,
	                                                 uint8_t SCIds) {
	   (void)SId, (void)SCIds;
	   return false;
	}

	bool frontendHandler::isPrimaryService		(uint32_t SId,
	                                                 uint8_t x) {
	   (void)SId; (void)x;
	   return false;
	}

	bool frontendHandler::isAudioService		(uint32_t x,
	                                                 uint8_t y) {
	   (void)x; (void)y;
	   return false;
	}

	bool frontendHandler::isPacketService		(uint32_t x,
	                                                 uint8_t y)  {
	   (void)x; (void)y;
	   return false;
	}

	bool frontendHandler::is_SPI			(uint32_t x) {
	   (void)x;
	   return false;
	}

	void  frontendHandler::from_subCh_toId   (uint8_t subChId,
                                             uint32_t &SId, uint8_t &SCIds) {
	   SId	= 0; SCIds = 0;
	}

	std::vector<uint8_t>
                 frontendHandler::get_secondaryServices	(uint32_t SId) {
	   (void)SId;
	   std::vector<uint8_t> res;
	   return res;
	}

	int frontendHandler::FIG07_value		() {
	   return -1;
	}

	void frontendHandler::getFreqs			(uint32_t x,
	                                                 std::vector<uint32_t> & y) {
	   (void)x; (void)y;
	}

	void frontendHandler::getServiceName		(QString & s1,
	                                                 QString & s2,
	                                                 uint32_t v1,
	                                                 uint8_t v2) {
	   (void)s1; (void)s2; (void)v1; (void)v2;
	}

	void frontendHandler::mapNameToId		(const QString &s1,
	                                                 uint32_t &SId,
	                                                 uint8_t &SCIds) {
	   (void)s1;
	   SId		= 0; SCIds	= 0;
	}

        void frontendHandler::audioData			(uint32_t SId,
	                                                 uint8_t SCIds,
	                                                 audiodata &ad) {
	   SId		= 0;
	   SCIds	= 0;
	}

        void frontendHandler::packetData		(uint32_t SId,
	                                                 uint8_t SCIds,
	                                                 packetdata &pd) {
	   SId		= 0;
	   SCIds	= 0;
	}

	uint32_t frontendHandler::julianDate		() {
	   return 0;
	}

	QList<contentType> frontendHandler::contentPrint	() {
	   QList<contentType> res;
	   return res;
	}

	void frontendHandler::stopService		(uint32_t SId,
	                                                 uint8_t SCIds) {
	   (void)SId; (void)SCIds;
	}

	bool frontendHandler::setAudioChannel		(audiodata & ad,
	                                         RingBuffer<std::complex<int16_t>> *b,
	                                         FILE *f, int flag) {
	   (void)b; (void)f; (void)flag;
	   return false;
	}

	bool frontendHandler::setDataChannel		(packetdata &pd,
	                                                 RingBuffer<uint8_t> *b,
	                                                int flag) {
	   (void)b; (void)flag;
	   return false;
	}

	std::vector<basicService>
	               frontendHandler::getServices	() {
	   std::vector<basicService> res;
	   return res;
	}

