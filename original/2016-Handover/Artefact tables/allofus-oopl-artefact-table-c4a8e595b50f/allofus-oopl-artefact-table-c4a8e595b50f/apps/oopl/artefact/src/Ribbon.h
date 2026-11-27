#pragma once

#include "ofMain.h"
#include "ofxTween.h"
#include "RibbonEvent.h"

class Ribbon {

public:
    // mode
    enum Mode {
        MODE_SIN=0,
        MODE_NOISE,
        MODE_COREOGRAPHED_NOISE,
        MODE_STATIC,
        MODE_ANIMATE
    };
    static vector<string> modeNames;
    
    Ribbon();
    void setDefaults();
    void setup();
    void update();
    void draw();
    
    void setMode(Mode mode);
    Mode getMode();
    void animateTo(ofVec3f p);
    
    void setOffset(ofVec3f p);
    void tweenOffset(ofVec3f p, float time=1);
    ofVec3f getOffset();
    
    void open();
    void next();
    
    int id;
    Mode mode;
    bool isPaused;
    bool limitLength;
    
    // params
    float maxPoints;
    float thickness;
    ofFloatColor color;
    ofVec3f freq, amount;
    
    // animation
    vector<ofVec3f> animationPoints;
    int animationIndex;
    float animateTime;
    ofVec3f getFront();
    
    ofVec3f offset, offsetFrom, offsetTo;
	float wiggleFreq, wiggleAmp, wiggleSeed;
	ofVec3f groupFreq, groupAmp;
    
private:
    
    // ribbon points
    vector<ofVec3f> points;
    ofVec3f pCurrent, pFrom, pTo, pFront;
    float rnd, seed, rnd2, seed2;
    
    // tween
    ofxTween tween;
    ofxTween offsetTween;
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
	ofxTween::ofxEasingType easingType;
    
};