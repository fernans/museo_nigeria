//
//  AppRenderer.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 13/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once

#include "ofMain.h"
#include "InteractiveObject.h"
#include "LightConfig.h"
#include "Ribbon.h"
#include "Content.h"
#include "SlideShowManager.h"
#include "SlideShowEvent.h"
#include "RibbonManager.h"
#include "UI.h"
#include "SlideShowEvent.h"

#define LIGHT_COUNT 3
#define UI_SPACER 84

class AppRenderer : public InteractiveObject {
public:
    AppRenderer();
    
    void setDefaults();
	void setup(Content* content, SlideShowManager* slideShowManager, RibbonManager* ribbonManager);
	void allocateFBO();

	void update();

	void draw();
	void drawBG();
    void drawScene(bool drawGrey=false);
    void startLights();
    void endLights();

	void exit();
	
	void keyPressed(int key);
	void mouseDragged(int x, int y, int button);
	void mousePressed(int x, int y, int button);
	void mouseReleased(int x, int y, int button);
	void windowResized(int w, int h);
    
    void onSlideShowEvent(SlideShowEvent& e);
    
    // content
    Content* content;
    
	// renderers
    SlideShowManager* slideShowManager;
    RibbonManager* ribbonManager;
    ofImage bg;
    UI ui;
    
    // cam
    ofEasyCam camera;
    ofVec3f cameraPos;
    bool usecamera;
    
    // lights
    bool lightsEnabled;
    ofLight lights[LIGHT_COUNT];
    LightConfig lightConfigs[LIGHT_COUNT];
    ofMaterial material;
    
    float fboSamples;
    
private:
	ofFbo fbo;

};