//
//  RibbonsConf.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"
#include "GUIConfigurable.h"
#include "RibbonManager.h"

//
// Config for App Renderer
// guifies certain app properties
//
class RibbonsConf : public GUIConfigurable {
public:
	
	void setup(RibbonManager* ribbonManager, ofxUIPageManager* guiManager){
        this->ribbonManager = ribbonManager;
        
        // base setup will create gui and common controls
        GUIConfigurable::setup(guiManager, "Ribbons", "GUI/ribbons.xml");
        
        // Ribbon
        ofxUIDropDownList * modeDD = new ofxUIDropDownList("rbn mode", Ribbon::modeNames);
        modeDD->setAllowMultiple(false);
        modeDD->setAutoClose(true);
        gui->addWidgetDown(modeDD);
        
		gui->addLabel("global");
		gui->addSlider("wigFreq", 0, 2, 0.1);
		gui->addSlider("wigAmp", 0, 10, 2);
		gui->addSlider("groupFreqX", 0, 0.2, 0.08);
		gui->addSlider("groupFreqY", 0, 0.2, 0.09);
		gui->addSlider("groupFreqZ", 0, 0.2, 0.1);
		gui->addSlider("groupAmpX", 0, 1000, 800);
		gui->addSlider("groupAmpY", 0, 1000, 300);
		gui->addSlider("groupAmpZ", 0, 1000, 500);
        
        string rn;
        for (int i = 0; i < ribbonManager->ribbons.size(); i++) {
            rn = ofToString(i+1);
            Ribbon* ribbon = &ribbonManager->ribbons[i];
			gui->addLabel("Ribbon "+rn);
			// colour
			/*
            gui->addSlider(rn + "r", 0, 1, &ribbon->color.r)->setIncrement(0.1);
            gui->addSlider(rn + "g", 0, 1, &ribbon->color.g)->setIncrement(0.1);
            gui->addSlider(rn + "b", 0, 1, &ribbon->color.b)->setIncrement(0.1);
			*/
			// size
            gui->addSlider(rn + "length", 1, 600, &ribbon->maxPoints)->setIncrement(1);
            gui->addSlider(rn + "thick", 1, 60, &ribbon->thickness)->setIncrement(1);
            /*
            gui->addSlider(rn + "frqx", 0, 2, &ribbon->freq.x)->setIncrement(0.1);
            gui->addSlider(rn + "frqy", 0, 2, &ribbon->freq.y)->setIncrement(0.1);
            gui->addSlider(rn + "frqz", 0, 2, &ribbon->freq.z)->setIncrement(0.1);
            gui->addSlider(rn + "amtx", 0, 600, &ribbon->amount.x)->setIncrement(1);
            gui->addSlider(rn + "amty", 0, 600, &ribbon->amount.y)->setIncrement(1);
            gui->addSlider(rn + "amtz", 0, 600, &ribbon->amount.z)->setIncrement(1);
            gui->addSlider(rn + "speed", 1, 4, &ribbon->animateTime)->setIncrement(.1);
			*/
        }
        
		postSetupGUI();
    }
    
    void guiEvent(ofxUIEventArgs &e){
        GUIConfigurable::guiEvent(e);
        string widgetName = e.widget->getName();
        
        if(widgetName == "rbn mode") {
            ofxUIDropDownList *dd = (ofxUIDropDownList *) e.widget; 
            vector<ofxUILabelToggle *> toggles = dd->getToggles();
            for (int i=0; i<toggles.size(); i++) {
                if (toggles.at(i)->getValue()) {
                    for (int j = 0; j < ribbonManager->ribbons.size(); j++) {
                        Ribbon* ribbon = &ribbonManager->ribbons[j];
                        ribbon->mode = (Ribbon::Mode)i;
                    }
                }
            }
        }

		else {
			for (int j = 0; j < ribbonManager->ribbons.size(); j++) {
                Ribbon* ribbon = &ribbonManager->ribbons[j];
				if (widgetName=="wigFreq"){
					ofxUISlider *slider = (ofxUISlider *) e.widget; 
					ribbon->wiggleFreq = slider->getScaledValue();
				}
				else if (widgetName=="wigAmp"){
					ofxUISlider *slider = (ofxUISlider *) e.widget; 
					ribbon->wiggleAmp = slider->getScaledValue();
				}
				else if (widgetName=="groupFreqX"){
					ofxUISlider *slider = (ofxUISlider *) e.widget; 
					ribbon->groupFreq.x = slider->getScaledValue();
				}
				else if (widgetName=="groupFreqY"){
					ofxUISlider *slider = (ofxUISlider *) e.widget; 
					ribbon->groupFreq.y = slider->getScaledValue();
				}
				else if (widgetName=="groupFreqZ"){
					ofxUISlider *slider = (ofxUISlider *) e.widget; 
					ribbon->groupFreq.z = slider->getScaledValue();
				}
				else if (widgetName=="groupAmpX"){
					ofxUISlider *slider = (ofxUISlider *) e.widget; 
					ribbon->groupAmp.x = slider->getScaledValue();
				}
				else if (widgetName=="groupAmpY"){
					ofxUISlider *slider = (ofxUISlider *) e.widget; 
					ribbon->groupAmp.y = slider->getScaledValue();
				}
				else if (widgetName=="groupAmpZ"){
					ofxUISlider *slider = (ofxUISlider *) e.widget; 
					ribbon->groupAmp.z = slider->getScaledValue();
				}
            }
		}
        
    }
    
    RibbonManager* ribbonManager;
    
};