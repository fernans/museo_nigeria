//
//  AppRenderConf.h
//  impression
//
//  Created by XXX-XXX-XXX  // private email
//  Copyright (c) 2012 AllofUs. All rights reserved.
//

#pragma once

#include "ofMain.h"
#include "GUIConfigurable.h"
#include "AppRenderer.h"

//
// High Level app config
//
class AppConf : public GUIConfigurable {
public:
	void setup(ofBaseApp* app, ofxUIPageManager* guiManager);
    void guiEvent(ofxUIEventArgs &e);
};


class SceneRenderConf : public GUIConfigurable {
public:
	
	void setup(AppRenderer* appRenderer, ofxUIPageManager* guiManager){
        this->appRenderer = appRenderer;
        // base setup will create gui and common controls
        GUIConfigurable::setup(guiManager, "Scene Renderer");
        // camera
        gui->addWidgetDown(new ofxUILabel("camera", OFX_UI_FONT_LARGE));
        gui->addToggle("easy cam mouse", false);
        gui->addSlider("cam.x", -100, 100, &appRenderer->cameraPos.x)->setIncrement(1);
        gui->addSlider("cam.y", -100, 100, &appRenderer->cameraPos.y)->setIncrement(1);
        gui->addSlider("cam.z", 0, 1000, &appRenderer->cameraPos.z)->setIncrement(1);
        gui->addSpacer(0, UI_SLIDER_H);
		gui->addLabel("FBO");
        gui->addSlider("fbo samples", 0, 8, &appRenderer->fboSamples)->setIncrement(1);
        
        // lights: no longer used, removed from GUI
		/*
        gui->addSpacer(0, UI_SLIDER_H);
        gui->addWidgetDown(new ofxUILabel("lights", OFX_UI_FONT_LARGE));
        gui->addToggle( "lights enabled", &appRenderer->lightsEnabled, UI_BUTTON_H, UI_BUTTON_H);
        vector<string> lightTypeLabels;
        lightTypeLabels.push_back("directional");
        lightTypeLabels.push_back("spot");
        lightTypeLabels.push_back("point");
        string ln;
        for (int i = 0; i < LIGHT_COUNT; i++) {
            ln = "L" + ofToString(i+1); 
            LightConfig* light = &appRenderer->lightConfigs[i];
            gui->addLabel(ln);
            gui->addToggle(ln+" enabled", &light->isEnabled, UI_BUTTON_H, UI_BUTTON_H);
            // position
            gui->addSlider(ln+" pos x", -2000, 2000, &light->pos.x )->setIncrement(1);
            gui->addSlider(ln+" pos y", -2000, 2000, &light->pos.y )->setIncrement(1);
            gui->addSlider(ln+" pos z", -2000, 2000, &light->pos.z )->setIncrement(1);
            // target
            gui->addSlider(ln+" target x", -2000, 2000, &light->target.x )->setIncrement(1);
            gui->addSlider(ln+" target y", -2000, 2000, &light->target.y )->setIncrement(1);
            gui->addSlider(ln+" target z", -2000, 2000, &light->target.z )->setIncrement(1);
            // concentration
            gui->addSlider(ln+" concentration", 0, 128, &light->concentration )->setIncrement(1);
            gui->addSlider(ln+" cutoff", 0, 90, &light->cutoff )->setIncrement(1);
            gui->addSlider(ln+" attenuation const", 0, 2, &light->attenuationConst )->setIncrement(1);
            // ambient
            gui->addSlider(ln+" ambr", 0, 1, &light->lightColorAmbient.r, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
            gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
            gui->addSlider(ln+" ambg", 0, 1, &light->lightColorAmbient.g, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
            gui->addSlider(ln+" ambb", 0, 1, &light->lightColorAmbient.b, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
            gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
            // diffuse
            gui->addSlider(ln+" difr", 0, 1, &light->lightColorDiffuse.r, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
            gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
            gui->addSlider(ln+" difg", 0, 1, &light->lightColorDiffuse.g, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
            gui->addSlider(ln+" difb", 0, 1, &light->lightColorDiffuse.b, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
            gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
            // specular
            gui->addSlider(ln+" specr", 0, 1, &light->lightSpecular.r, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
            gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
            gui->addSlider(ln+" specg", 0, 1, &light->lightSpecular.g, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
            gui->addSlider(ln+" specb", 0, 1, &light->lightSpecular.b, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
            gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
            gui->addSpacer(0, UI_SLIDER_H);
            
        }
		*/

		postSetupGUI();
        
    }
    
    void guiEvent(ofxUIEventArgs &e){
        GUIConfigurable::guiEvent(e);
        string widgetName = e.widget->getName();
        
        if (widgetName == "easy cam mouse") {
            ofxUIToggle *toggle = (ofxUIToggle *) e.widget;
            if (toggle->getValue()) appRenderer->camera.enableMouseInput();
            else appRenderer->camera.disableMouseInput();
        }
        
        else if(widgetName == "directional") {
            //appRenderer->lightConfigs[0].type = 0;
            for (int i = 0; i < LIGHT_COUNT; i++) {
                appRenderer->lightConfigs[i].type = 0;
            }
        }    
        else if(widgetName == "spot") {
            //appRenderer->lightConfigs[0].type = 1;
            for (int i = 0; i < LIGHT_COUNT; i++) {
                appRenderer->lightConfigs[i].type = 1;
            }		
        }
        else if (widgetName == "point") {
            //appRenderer->lightConfigs[0].type = 2;
            for (int i = 0; i < LIGHT_COUNT; i++) {
                appRenderer->lightConfigs[i].type = 2;
            }
        }
        
        
    }
    
    AppRenderer* appRenderer;
    
};
