//
//  AudioPlayer
//  Currently not being used as there's no audio content!

#pragma once
#include "MediaPlayer.h"

class AudioPlayer : public MediaPlayer {
public:
	void setup(ofSoundPlayer* audio);
	void update();
	void draw();
    void playMedia();
    void pauseMedia();
    void resetMedia(); 
protected:
    ofSoundPlayer* audio;
    
};