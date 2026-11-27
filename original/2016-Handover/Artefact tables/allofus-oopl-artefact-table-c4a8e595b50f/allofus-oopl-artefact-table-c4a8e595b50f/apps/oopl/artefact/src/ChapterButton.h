//
//  ChapterButton.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 23/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "UIElement.h"
#include "UIElementEvent.h"

class ChapterButton : public UIElement {
public:
    
    ChapterButton();
	void setup(ofImage * image);
	void update();
	void draw();
	
	virtual void onDragOutside(int x, int y, int button) {
        isPressed = false;
	}
	
	virtual void onPress(int x, int y, int button) {
        isPressed = true;
		if (getIsShown()) {
			ofLogVerbose() << "send click";
			//if (!isEnabled || state == STATE_CLOSED) return;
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
	ofImage* image;
    
private:
    float alpha;
};