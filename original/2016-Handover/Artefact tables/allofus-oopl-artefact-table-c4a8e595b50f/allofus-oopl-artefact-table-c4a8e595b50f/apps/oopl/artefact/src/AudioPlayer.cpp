#include "AudioPlayer.h"

void AudioPlayer::setup(ofSoundPlayer* audio) {
    this->audio = audio;
    MediaPlayer::setup();
}

void AudioPlayer::update() {
    MediaPlayer::update();
}

void AudioPlayer::draw() {
    MediaPlayer::draw();
}

void AudioPlayer::playMedia(){
    audio->play();
    audio->setPaused(false);
}

void AudioPlayer::pauseMedia(){
    audio->setPaused(true);
}

void AudioPlayer::resetMedia(){
    audio->stop();
    MediaPlayer::resetMedia();
}