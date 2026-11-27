//
//  MediaPlayer
//  Base class for specific media players e.g. audio and video

#pragma once
#include "UIElement.h"
#include "ImageButton.h"

class MediaPlayer : public UIElement {
public:
	virtual void setup();
	virtual void update();
	virtual void draw();
    virtual void playMedia();
    virtual void pauseMedia();
    virtual void resetMedia();
    virtual void enable();
    virtual void disable();
    
    virtual void onPress(int x, int y, int button);
	virtual void onRelease(int x, int y, int button);
	virtual void onReleaseOutside(int x, int y, int button);
    
protected:
    bool isPressed, isPlaying, isEnabled;
    float progress, progressBarWidth, progressBarHeight;
	ofColor progressBarColour;
    
};