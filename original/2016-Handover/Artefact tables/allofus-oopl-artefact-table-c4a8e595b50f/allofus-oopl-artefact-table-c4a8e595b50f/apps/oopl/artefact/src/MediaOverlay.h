//
//  MediaOverlay.h
//  Opens a larger image or video over the top of a slide
//  the media position and transform is set to match the slide image initially
//  It then tweens open

#pragma once
#include "ImageBlock.h"
#include "VideoPlayer.h"
#include "ofxTween.h"

class MediaOverlay : public ImageBlock  {
public:
	MediaOverlay();
	void setup(ofVideoPlayer* video);
	void setup(ofImage* image);
	void show(ofRectangle rect);
	void hide();
	void update();
	void draw();

private:
	bool isVideo;
	VideoPlayer videoPlayer;
	ofRectangle minRect;
	ofRectangle maxRect;
	ofxEasingQuad easeQuad;
	int border;
};