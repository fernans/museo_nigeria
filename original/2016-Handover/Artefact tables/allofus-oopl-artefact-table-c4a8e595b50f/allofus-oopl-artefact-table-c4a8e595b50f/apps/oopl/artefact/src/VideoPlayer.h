//
//  VideoPlayer
//  Simple video player which draws the ofVideoPlayer pointer passed to it
//  Handles position and size and draws in a progress bar

#pragma once
#include "MediaPlayer.h"

class VideoPlayer : public MediaPlayer {
public:
	void setup(ofVideoPlayer* video);
	void update();
	void draw(int x, int y, int w, int h);
    void playMedia();
    void pauseMedia();
    void resetMedia();
    void enable();
    ofVideoPlayer* video;
protected:
};