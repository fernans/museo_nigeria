//
//  UIElement.cpp
//  LAI
//
//  Created by XXX-XXX-XXX (private author) on 10/10/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "UIElement.h"

UIElement::UIElement() {
    ofxMSAInteractiveObject::ofxMSAInteractiveObject();
    position = ofPoint(0, 0);
    centreRegPoint = true;
    timeOpening = timeClosing = 1.;
    timeOpen = 4.;
    state = STATE_CLOSED;
    doStayOpen = true;
    showProgress = 0;
    isEnabled = true;
    debug = false;
    disableAllEvents();
    // events
    ofAddListener(timer.timerCompleteEvent, this, &UIElement::onSimpleTimerEvent);
}

void UIElement::setup() {
}

void UIElement::update() {
	//if (timer.isActive) {
		switch (state) {
			case STATE_OPENING:
				showProgress += 1/(ofGetFrameRate()*timeOpening);
				break;
			case STATE_OPEN:
				showProgress = 1;
				break;
			case STATE_CLOSING:
				showProgress -= 1/(ofGetFrameRate()*timeOpening);
				break;
			case STATE_CLOSED:
				showProgress = 0;
				break;
			default:
				break;
		}
		showProgress = ofClamp(showProgress, 0, 1);
	//}
}

void UIElement::draw() {
}


void UIElement::show() {
    isEnabled = true;
    state = STATE_OPENING;
    timer.start(timeOpening);
}

void UIElement::stayOpen() {
    state = STATE_OPEN;
    if (!doStayOpen) {
        timer.start(timeOpen);
    }
}

void UIElement::hide() {
    isEnabled = false;
    state = STATE_CLOSING;
    timer.start(timeClosing);
}


string UIElement::getStateString() {
	string s = "";
    switch (state) {
        case STATE_OPENING:
            s+= "OPENING";
            break;
        case STATE_OPEN:
            s+= "OPEN";
            break;
        case STATE_CLOSING:
            s+= "CLOSING";
            break;
        case STATE_CLOSED:
            s+= "CLOSED";
            break;
        default:
            s+= "NOT SET";
            break;
    }
	s+= ofToString( timer.getTimeRemaining() );
	s+= (timer.isActive) ? " active" : " inactive";
	return s;
}


bool UIElement::getIsShown() {
    if (state == STATE_OPEN || state == STATE_OPENING) return true;
    else return false;
}

bool UIElement::getIsHidden() {
    if (state == STATE_CLOSED) return true;
    else return false;
}

UIElement::State UIElement::getState() {
	return state;
}

//////////////////////////////////////////////////////////////////////////////////
// custom event listeners
//////////////////////////////////////////////////////////////////////////////////

void UIElement::onSimpleTimerEvent(SimpleTimerEvent &e) {
    ofLogNotice("UIElement::onSimpleTimerEvent "+ e.toString());
    onStateComplete();
    switch (state) {
        case STATE_OPENING:
            stayOpen();
            break;
        case STATE_OPEN:
            hide();
            break;
        case STATE_CLOSING:
            state = STATE_CLOSED;
            showProgress = 0;
            break;
        case STATE_CLOSED:
            break;
        default:
            break;
    }
}