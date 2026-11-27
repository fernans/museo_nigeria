//
//  ImageBlock.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 20/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//
#pragma once
#include "UIElement.h"
#include "ofxTextSuite.h"


class ImageBlock : public UIElement  {
public:
    ImageBlock();
    void setDefaults();
    void refresh();
	void setup(ofImage* image, ofImage* shadow=NULL);
	virtual void draw();
	virtual void drawDebug();
    float alpha;

	virtual void onDragOutside(int x, int y, int button) {
        isPressed = false;
	}
	virtual void onPress(int x, int y, int button) {
        isPressed = true;
		if (getIsShown() && isEnabled && _mouseOver) {
			string state = getIsShown()?"shown ":"";
			state += isEnabled?"enabled ":"";
			state += _mouseOver?"_mouseOver ":"";
			ofLogNotice() << "ImageBlock PRESS " << name << " " << state;
			UIElementEvent eventArgs(UIElementEvent::TYPE_PRESSED, id);
			ofNotifyEvent(uiElementEvent, eventArgs);
		}
	}
	virtual void onRelease(int x, int y, int button) {
        isPressed = false;
	}
	virtual void onReleaseOutside(int x, int y, int button) {
        isPressed = false;
	}
    bool isPressed;
	float rotation;

protected:
    ofImage* image;
    ofImage* shadow;
    float border;
};