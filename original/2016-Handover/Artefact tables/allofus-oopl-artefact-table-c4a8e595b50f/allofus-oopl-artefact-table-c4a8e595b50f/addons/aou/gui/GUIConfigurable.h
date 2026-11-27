//
//  GUIConfigurable.h
//  impression
//
//  Created by XXX-XXX-XXX  // private email
//  Copyright (c) 2012 AllofUs. All rights reserved.
//

#pragma once

#include "ofMain.h"
#include "ofxUIPageManager.h"
#include "ofxUI.h"

#define UI_SLIDER_W 60
#define UI_SLIDER_SMALL_W 60
#define UI_SLIDER_H 10
#define UI_BUTTON_H 10

//
// Base class that encapsulates common code for creating a new gui page
// and gluing paramaters to gui widgets
//
class GUIConfigurable {
public:
    
    ofxUIPageManager* guiManager;
    ofxUICanvas *gui;
	string title, path;
    
    
	virtual void setup(){}
    
    void setup(ofxUIPageManager* guiManager, string title, string path=""){
        this->guiManager = guiManager;
        this->title = title;
        this->path = path;
		gui = guiManager->createPage(title);
    }
    
    virtual void exit(){
        ofLogNotice("deleting gui for " + title);
        delete gui;
    }
    
    // gui event listener
    // override this method to implement additional actions for ui widgets
    virtual void guiEvent(ofxUIEventArgs &e){
        // ofLogNotice("GUIConfigurable guiEvent : " + e.widget->getName());
    }
	
	virtual void postSetupGUI(){
        // autosize
        gui->addSpacer(0, 40);
        gui->autoSizeToFitWidgets();
        // add listener for gui events
        ofAddListener(gui->newGUIEvent, this, &GUIConfigurable::guiEvent);
        // add gui page to gui manager
        //guiManager->addPage(gui);
    }

    
};