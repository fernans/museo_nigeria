#include "MediaPlayer.h"

void MediaPlayer::setup() {
    enableMouseEvents();
    isPressed = isPlaying = isEnabled = debug = false;
    progress = progressBarWidth = 0;
}

void MediaPlayer::update() {
	// Override to implement
}

void MediaPlayer::draw() {
    if (debug){
        ofSetColor(200, 0, 0, 255);
        ofRect(x, y, width, height);
        ofSetColor(255);
    }
}

void MediaPlayer::playMedia(){
    isPlaying = true;
}

void MediaPlayer::pauseMedia(){
    isPlaying = false;
}

void MediaPlayer::resetMedia(){
    isPlaying = false;
    isPressed = false;
    isEnabled = false;
}

void MediaPlayer::enable(){
    isEnabled = true;
}

void MediaPlayer::disable(){
    isEnabled = false;
    
}

void MediaPlayer::onPress(int x, int y, int button) {
	if (!isEnabled) return;
	isPressed = true;
	if (isPlaying){
		isPlaying = false;
		pauseMedia();
	}
	else {
		isPlaying = true;
		playMedia();
	}
}

void MediaPlayer::onRelease(int x, int y, int button) {
	if (!isEnabled) return;
	isPressed = false;
}

void MediaPlayer::onReleaseOutside(int x, int y, int button) {
	if (!isEnabled) return;
	isPressed = false;
}