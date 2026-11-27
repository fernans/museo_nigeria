//
//  ContentConf.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 14/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once

#include "ofMain.h"
#include "GUIConfigurable.h"
#include "Content.h"
#include "AppRenderer.h"
#include "LayoutEvent.h"

class FontsConf : public GUIConfigurable {
public:
	
	void setup(Fonts* fonts, AppRenderer* appRenderer, ofxUIPageManager* guiManager){
        this->fonts = fonts;
        this->appRenderer = appRenderer;
        
        // base setup will create gui and common controls
        GUIConfigurable::setup(guiManager, "Text", "GUI/text.xml");
        
        // Table title and date
        gui->addWidgetDown(new ofxUILabel("Table Title Font", OFX_UI_FONT_MEDIUM));
        gui->addSlider("ttsize", 1, 100, &fonts->tableTitleProps.size)->setIncrement(1);
        gui->addSlider("ttlineht", 1, 100, &fonts->tableTitleProps.lineHeight, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
        gui->addSlider("ttletspc", 0, 20, &fonts->tableTitleProps.letterSpacing, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.01);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
        gui->addSpacer(0, UI_SLIDER_H);
        
        gui->addWidgetDown(new ofxUILabel("Table Date Font", OFX_UI_FONT_MEDIUM));
        gui->addSlider("tdsize", 1, 100, &fonts->tableDateProps.size)->setIncrement(1);
        gui->addSlider("tdlineht", 1, 100, &fonts->tableDateProps.lineHeight, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
        gui->addSlider("tdletspc", 0, 20, &fonts->tableDateProps.letterSpacing, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.01);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
        gui->addSpacer(0, UI_SLIDER_H);
        
        
        
        // Slide Title
        gui->addWidgetDown(new ofxUILabel("Title Font", OFX_UI_FONT_MEDIUM));
        gui->addToggle("tdebug", &fonts->titleBlockParams.drawDebug, UI_SLIDER_H, UI_SLIDER_H);
        gui->addSlider("tsize", 1, 100, &fonts->titleProps.size)->setIncrement(1);
        gui->addSlider("tlineht", 1, 100, &fonts->titleProps.lineHeight, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
        gui->addSlider("tletspc", 0, 20, &fonts->titleProps.letterSpacing, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.01);
        //gui->addSlider("tscpsiz", 0, 20, &fonts->titleProps.spaceSize, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
        gui->addSlider("tmaxw", 1, 1000, &fonts->titleBlockParams.maxWidth, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
        gui->addSlider("tpadv", 0, 60, &fonts->titleBlockParams.paddingV, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(1);
        gui->addSlider("tpadh", 0, 60, &fonts->titleBlockParams.paddingH, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
        gui->addSpacer(0, UI_SLIDER_H);
        
        
        // Slide Body
        gui->addWidgetDown(new ofxUILabel("Body Font", OFX_UI_FONT_MEDIUM));
        gui->addToggle("bdebug", &fonts->bodyBlockParams.drawDebug, UI_SLIDER_H, UI_SLIDER_H);
        gui->addSlider("bsize", 1, 100, &fonts->bodyProps.size)->setIncrement(1);
        gui->addSlider("blineht", 1, 100, &fonts->bodyProps.lineHeight, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
        gui->addSlider("bletspc", 0, 20, &fonts->bodyProps.letterSpacing, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.01);
        //gui->addSlider("bscpsiz", 0, 20, &fonts->bodyProps.spaceSize, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
        gui->addSlider("bmaxw", 1, 1000, &fonts->bodyBlockParams.maxWidth, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
        gui->addSlider("bpadv", 0, 60, &fonts->bodyBlockParams.paddingV, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(1);
        gui->addSlider("bpadh", 0, 60, &fonts->bodyBlockParams.paddingH, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
        gui->addSpacer(0, UI_SLIDER_H);
        
        
        // buttons
        gui->addWidgetDown(new ofxUILabel("Button Label Font", OFX_UI_FONT_MEDIUM));
        gui->addSlider("blsize", 1, 100, &fonts->buttonLabelProps.size)->setIncrement(1);
        gui->addSlider("bllineht", 1, 100, &fonts->buttonLabelProps.lineHeight, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.1);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
        gui->addSlider("blletspc", 0, 20, &fonts->buttonLabelProps.letterSpacing, UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(.01);
        gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
        gui->addSpacer(0, UI_SLIDER_H);

		gui->addLabel("Subtitle Font");
		gui->addSlider("stsize", 1, 100, &fonts->subTitleProps.size)->setIncrement(1);
		gui->addSlider("stlineht", 1, 100, &fonts->subTitleProps.lineHeight)->setIncrement(.1);
		gui->addSlider("stpadv", 0, 60, &fonts->subTitleBlockParams.paddingV)->setIncrement(1);
		gui->addSlider("stpadh", 0, 60, &fonts->subTitleBlockParams.paddingH)->setIncrement(1);

		gui->addSpacer(0, 10);
		gui->addButton("update", false);

		postSetupGUI();
        
    }
    
    void guiEvent(ofxUIEventArgs &e){
        GUIConfigurable::guiEvent(e);
		string widgetName = e.widget->getName();
		if (widgetName=="update") {
			notifyUpdate();
		}
    }

	void notifyUpdate(){
		fonts->setupFonts();
		// notify app of layout change
		static LayoutEvent layoutEvent(LayoutEvent::FONT_CHANGED);
		ofNotifyEvent(LayoutEvent::events, layoutEvent);
	}
    
    Fonts* fonts;
    AppRenderer* appRenderer;
    
};