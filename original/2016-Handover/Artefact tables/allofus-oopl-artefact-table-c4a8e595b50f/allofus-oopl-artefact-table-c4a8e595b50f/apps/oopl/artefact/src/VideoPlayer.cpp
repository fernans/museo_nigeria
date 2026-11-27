#include "VideoPlayer.h"

void VideoPlayer::setup(ofVideoPlayer* video) {
    this->video = video;
	video->setLoopState(OF_LOOP_NONE);
    width = video->width;
    height = video->height;
	// set progress bar styling, these are defined in the base class
	progressBarHeight = 10;
	progressBarColour.set(30);
    MediaPlayer::setup();
}

void VideoPlayer::update() {
    video->update();
    MediaPlayer::update();
    progress = video->getPosition();
}

void VideoPlayer::draw(int x, int y, int w, int h) {
    if (video->isPlaying()){
		video->draw(x, y, w, h);
    }
	// Draw a simple progress bar under the video
	// Use the w passed in in order to scale with the video as it opens/closes
	ofSetColor(progressBarColour);
    progressBarWidth = ofLerp(progressBarWidth, w*progress, 0.9);
	ofRect(x, y + h, 0, progressBarWidth, progressBarHeight);
	ofSetColor(255);
    MediaPlayer::draw();
}

void VideoPlayer::playMedia(){
    video->play();
    MediaPlayer::playMedia();
}

void VideoPlayer::pauseMedia(){
	video->setPaused(true);
    MediaPlayer::pauseMedia();
}

void VideoPlayer::resetMedia(){
	video->setPaused(true);
    video->setPosition(0);
    MediaPlayer::resetMedia();
}

void VideoPlayer::enable(){
    MediaPlayer::enable();
}