//
//  SlideConf.h
//

#pragma once
#include "ofMain.h"
#include "GUIConfigurable.h"
#include "Slide.h"
#include "SlideShowManager.h"

//
// Config for App Renderer
// guifies certain app properties
//
class SlideConf : public GUIConfigurable {
public:
	
	void setup(SlideParams* slide, SlideShowManager* manager, ofxUIPageManager* guiManager){
        this->slide = slide;
		this->manager = manager;
        // base setup will create gui and common controls
        GUIConfigurable::setup(guiManager, "Slide", "GUI/slide.xml");
        gui->addWidgetDown(new ofxUILabel("Timings", OFX_UI_FONT_MEDIUM));     
        gui->addSlider("opening", 0.1, 3, &slide->openingDuration)->setIncrement(.1);
		gui->addToggle("debug", &slide->debug);
		postSetupGUI();
    }
    
    void guiEvent(ofxUIEventArgs &e){
    }
    
    SlideParams* slide;
	SlideShowManager* manager;
    
};