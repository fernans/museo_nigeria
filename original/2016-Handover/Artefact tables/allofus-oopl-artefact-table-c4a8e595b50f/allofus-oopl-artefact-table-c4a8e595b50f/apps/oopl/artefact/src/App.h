//
//  App
//  Main Artefact Table app
//  Kicks of content loading
//  Inits the GUI and all renderers

#pragma once
#include "ofMain.h"
#include "ofxUIPageManager.h"
#include "AppRenderer.h"
#include "AppRenderConf.h"
#include "Content.h"
#include "ContentConf.h"
#include "ofxXmlSettings.h"
#include "SlideShowManager.h"
#include "RibbonManager.h"
#include "RibbonsConf.h"
#include "SlideConf.h"
#include "SimpleTimer.h"
#include "ofxArgs.h"

class App : public ofBaseApp {
public:
	void setup();
	void update();
	void draw();
	void exit();
	
	void keyPressed(int key);
	void mousePressed(int x, int y, int button);
	void windowResized(int w, int h);

	int idleTimeout, idleRemaining;
    
private:
    
    ofxUIPageManager guiManager;
    
    // render
    AppRenderer appRenderer;
    AppConf appConf;
    SceneRenderConf sceneRenderConf;
    SlideShowManager slideShowManager;
    RibbonManager ribbonManager;
    RibbonsConf ribbonsConf;
    SlideConf slideConf;
    
    // content
    Content content;
    FontsConf fontsConf;
    ofxXmlSettings contentXml;
    
	// idle timer
    SimpleTimer timer;
	void onIdleTimeReached(SimpleTimerEvent &e);
};