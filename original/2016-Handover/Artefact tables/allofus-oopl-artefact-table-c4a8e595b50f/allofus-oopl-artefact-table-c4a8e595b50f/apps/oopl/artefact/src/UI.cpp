//
//  UI.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 23/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "UI.h"

UI::UI() {
    arrowPadH = 84;
}

void UI::setup(Content* content) {
    
    this->content = content;
    // load and set assets
    navBar.loadImage("images/ui/navBar.png");
    leftArrow.setup("images/ui/arrows/arrowLeft.png","images/ui/arrows/arrowLeftPressed.png");
    rightArrow.setup("images/ui/arrows/arrowRight.png","images/ui/arrows/arrowRightPressed.png");
    //closeButton.setup("images/ui/buttons/Close.png","images/ui/buttons/ClosePressed.png");
	contentsButton.setup("images/ui/buttons/Chapter.png","images/ui/buttons/Chapter_down.png");
    
    navButtons.assign(5, ImageButton());
    buttonsWidth = 0;
	buttonCount = content->model.slideShowCount;
    for (int i=0; i<buttonCount; i++) {
        string prefix = "B" + ofToString(i+1);
        if (content->model.getSlideShow(i) != NULL) {
			navButtons[i].labelColour = ofColor(255.0, 0.0, 0.0);
			navButtons[i].labelColourPressed.setHex(content->model.getSlideShow(i)->colour);
            navButtons[i].label = content->model.getSlideShow(i)->buttonLabel;
            navButtons[i].labelFont = &content->assets.fonts.buttonLabelFont;
        }
		string up = prefix;
		string down = prefix + "-down";
		if (i == buttonCount-1 && buttonCount < 5) {
			up = prefix + "-rounded";
			down = "B5-down";
		}
        navButtons[i].setup("images/ui/buttons/"+up+".png","images/ui/buttons/"+down+".png");
        navButtons[i].id = i;
        navButtons[i].doStayOpen = true;
        navButtons[i].show();
        ofAddListener( navButtons[i].uiElementEvent, this, &UI::onNavButtonPress);
        buttonsWidth += navButtons[i].getWidth();
    }
    
    
    // titleParams, dateParams
    titleParams.font = &content->assets.fonts.tableTitle;
    titleParams.textColour = ofFloatColor(0,0,0,1);
    titleParams.bgColour = ofFloatColor(0,0,0,0);
    titleParams.drawDebug = false;
    titleParams.maxWidth = 800;
    title.setup(&titleParams, content->model.title);
    title.show();
    
    dateParams.font = &content->assets.fonts.tableDate;
    dateParams.textColour = ofFloatColor(0,0,0,1);
    dateParams.bgColour = ofFloatColor(0,0,0,0);
    dateParams.drawDebug = false;
    date.setup(&dateParams, content->model.date);
    date.show();
    
    
    // events
    ofAddListener(SlideShowEvent::events, this, &UI::onSlideShowEvent);
    ofAddListener(LayoutEvent::events, this, &UI::onLayoutEvent);
    ofAddListener(leftArrow.uiElementEvent, this, &UI::onLeftArrowPress);
    ofAddListener(rightArrow.uiElementEvent, this, &UI::onRightArrowPress);
    //ofAddListener(closeButton.uiElementEvent, this, &UI::onCloseButtonPress);
	ofAddListener(contentsButton.uiElementEvent, this, &UI::onContentsButtonPress);
}

void UI::update() {
    leftArrow.setPos(arrowPadH, (ofGetHeight()*.5)-(leftArrow.getHeight()*.5));
    leftArrow.update();
    rightArrow.setPos(ofGetWidth()-arrowPadH-rightArrow.getWidth(), (ofGetHeight()*.5)-(rightArrow.getHeight()*.5));
    rightArrow.update();
    //closeButton.setPos(ofGetWidth()-500, 200);
    //closeButton.update();

	contentsButton.setPos(arrowPadH-30,0);
	contentsButton.update();
    
    float x = (int) ofGetWidth()*.5 - buttonsWidth*.5;
    float y = ofGetHeight()-navButtons[0].getHeight();
    for (int i=0; i<buttonCount; i++) {
        navButtons[i].setPos(x, y);
        navButtons[i].update();
        x += navButtons[i].getWidth();
    }
    
    title.update();
    date.update();
}

void UI::draw() {
    leftArrow.draw();
    rightArrow.draw();
    //closeButton.draw();
    ofSetColor(255);
    for (int i=0; i<buttonCount; i++) {
        navButtons[i].draw();
    }
	contentsButton.draw();
    title.position.set((int)(ofGetWidth()*.5-title.width*.5), 25);
    title.draw();
    date.position.set((int)(ofGetWidth()*.5-date.width*.5), 90);
    date.draw();
}

void UI::exit() {
}

//////////////////////////////////////////////////////////////////////////////////
// oF event handlers
//////////////////////////////////////////////////////////////////////////////////
void UI::keyPressed (int key) {}
void UI::mouseDragged(int x, int y, int button) {}
void UI::mousePressed(int x, int y, int button) {}
void UI::mouseReleased(int x, int y, int button) {}
void UI::windowResized(int w, int h) {}

//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////


void UI::onLayoutEvent(LayoutEvent& e){
    if (e.type==LayoutEvent::ARROWS_HIDE_LEFT) {
        leftArrow.hide();
        //leftArrow.set
    } else if (e.type==LayoutEvent::ARROWS_SHOW_LEFT) {
        leftArrow.show();
    } else if (e.type==LayoutEvent::ARROWS_HIDE_RIGHT) {
        rightArrow.hide();
    } else if (e.type==LayoutEvent::ARROWS_SHOW_RIGHT) {
        rightArrow.show();
	} else if (e.type==LayoutEvent::CONTENTS_BUTTON_SHOW) {
		contentsButton.show();
	} else if (e.type==LayoutEvent::CONTENTS_BUTTON_HIDE) {
		contentsButton.hide();
	}
    
    
	else if (e.type == LayoutEvent::FONT_CHANGED) {
		title.refreshParams(&titleParams);
		date.refreshParams(&dateParams);
		for (int i=0; i<buttonCount; i++) {
			string prefix = "B" + ofToString(i+1);
			if (content->model.getSlideShow(i) != NULL) {
				navButtons[i].labelColour.set(255.0);
				navButtons[i].labelColourPressed.setHex(content->model.getSlideShow(i)->colour);
				navButtons[i].label = content->model.getSlideShow(i)->buttonLabel;
				navButtons[i].labelFont = &content->assets.fonts.buttonLabelFont;
			}
			string up = prefix;
			string down = prefix + "-down";
			if (i == buttonCount-1 && buttonCount < 5) {
				up = prefix + "-rounded";
				down = "B5-down";
			}
			navButtons[i].setup("images/ui/buttons/"+up+".png","images/ui/buttons/"+down+".png");
		}
	}
}

void UI::onSlideShowEvent(SlideShowEvent& e){
    ofLogVerbose("UI::onSlideShowEvent " + e.toString());
    switch (e.type) {
        case SlideShowEvent::SLIDE_SHOW_CLOSE:
            leftArrow.hide();
            rightArrow.hide();
            //closeButton.hide();
			contentsButton.hide();
            for (int i=0; i<buttonCount; i++) {
                navButtons[i].isSelected=false;
				navButtons[i].isEnabled=true;
                navButtons[i].isPressed=false;
            }
            break;
        case SlideShowEvent::SLIDE_SHOW_OPEN:
            for (int i=0; i<buttonCount; i++) {
                navButtons[i].isSelected=false;
            }
            navButtons[e.slideShowIndex].isSelected=true;
			closeButton.hide();
            break;
        case SlideShowEvent::SLIDE_SHOW_OPENED:
            //closeButton.show();
            break;
		case SlideShowEvent::OVERLAY_OPEN:
			leftArrow.isEnabled = false;
            rightArrow.isEnabled = false;
            //closeButton.isEnabled = false;
			for (int i=0; i<buttonCount; i++) {
                navButtons[i].isEnabled=false;
            }
			contentsButton.isEnabled = false;
			break;
		case SlideShowEvent::OVERLAY_CLOSE:
			leftArrow.isEnabled = true;
            rightArrow.isEnabled = true;
            //closeButton.isEnabled = true;
			for (int i=0; i<buttonCount; i++) {
                navButtons[i].isEnabled=true;
            }
			contentsButton.isEnabled = true;
			break;
        default:
            break;
    }
}

void UI::onLeftArrowPress(UIElementEvent& e){
    //ofLogVerbose("UI::onLeftArrowPress " + e.toString());
    if (e.type==UIElementEvent::TYPE_PRESSED) {
        SlideShowEvent slideShowEventPrev(SlideShowEvent::SLIDE_SHOW_PREVIOUS, 0);
        ofNotifyEvent(SlideShowEvent::events, slideShowEventPrev);
    }
}

void UI::onRightArrowPress(UIElementEvent& e){
    //ofLogVerbose("UI::onRightArrowPress " + e.toString());
    if (e.type==UIElementEvent::TYPE_PRESSED) {
        SlideShowEvent slideShowEventNext(SlideShowEvent::SLIDE_SHOW_NEXT, 0);
        ofNotifyEvent(SlideShowEvent::events, slideShowEventNext);
    }
}

void UI::onNavButtonPress(UIElementEvent& e){
    //ofLogVerbose("UI::onRightArrowPress " + e.toString());
    if (e.type==UIElementEvent::TYPE_PRESSED) {
        SlideShowEvent args(SlideShowEvent::SLIDE_SHOW_OPEN, e.id);
        ofNotifyEvent(SlideShowEvent::events, args);
		navButtons[e.id].isSelected = true;
    }
}

void UI::onCloseButtonPress(UIElementEvent& e){
    //ofLogVerbose("UI::onRightArrowPress " + e.toString());
    if (e.type==UIElementEvent::TYPE_PRESSED) {
        SlideShowEvent args(SlideShowEvent::SLIDE_SHOW_CLOSE, 0);
        ofNotifyEvent(SlideShowEvent::events, args);
    }
}

void UI::onContentsButtonPress(UIElementEvent& e){
    ofLogVerbose("UI::onContentsButtonPress " + e.toString());
    if (e.type==UIElementEvent::TYPE_PRESSED) {
        SlideShowEvent args(SlideShowEvent::SLIDE_SHOW_GO_TO_SLIDE, 0, -1);
        ofNotifyEvent(SlideShowEvent::events, args);
    }
}