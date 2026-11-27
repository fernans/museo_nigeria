//
//  Slide.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 14/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once

#include "TextBlock.h"
#include "SlideModel.h"
#include "ImageBlock.h"
#include "VideoPlayer.h"
#include "AudioPlayer.h"
#include "MediaOverlay.h";
#include "ofxTween.h"

#define border 60
#define shadowAlpha 20
#define shadowSize 4
#define bgWidth 1154
#define bgHeight 572
#define bgY 308
#define bodyPadX 604
#define bodyPadY 158
#define iconPadX -20
#define iconPadY -140
#define captionPadY -40

struct SlideParams {
    TextBlockParams * titleParams;
	TextBlockParams * subtitleParams;
    TextBlockParams * bodyParams;
	TextBlockParams * captionParams;
	TextBlockParams * bodyInvBlockParams;
    float openingDuration, closingDuration;
	bool debug;
	SlideParams(){
		debug = false;
	}
};

class Slide {
public:
    enum State {
        STATE_CLOSED,
        STATE_OPENING,
        STATE_OPEN,
        STATE_CLOSING
    };
    Slide();
	void setup(SlideModel* model, SlideParams* params);
    virtual void refreshParams(SlideParams* params);
	virtual void update();
	virtual void draw();
	void exit();
    
    virtual void open(bool reverse = false);
    virtual void close(bool reverse = false);
    State getState();
	bool isVideoPlaying();
    
    ofVec3f posFrom,posTo,pos;
	ofFloatColor highlight;
    
protected:
    
	void onImagePress(UIElementEvent& e);
	void onOverlayPress(UIElementEvent& e);

    State state;
    // content
    SlideModel* model;
    // formatting params
    SlideParams* params;
    TextBlockParams * titleParams;
    TextBlockParams * subtitleParams;
    TextBlockParams * bodyParams;
    TextBlockParams * captionParams;
    // renderers
	ofRectangle bgRect;
    TextBlock title, body, caption;
    ImageBlock image;
	MediaOverlay overlay;
    
    // tween
	float animateDistance;
    float openingDuration;
    ofxTween tween;
    float tweenValue, tweenFrom, progress;
    ofxEasingBounce easeBounce;
	ofxEasingCubic easeCubic;
	ofxEasingElastic easeElastic;
	ofxEasingLinear easeLinear;
	ofxEasingQuart easeQuart;
	ofxEasingBack easeBack;
	ofxEasingCirc easeCirc;
	ofxEasingExpo easeExpo;
	ofxEasingQuad easeQuad;
	ofxEasingQuint easeQuint;
	ofxEasingSine easeSine;
};