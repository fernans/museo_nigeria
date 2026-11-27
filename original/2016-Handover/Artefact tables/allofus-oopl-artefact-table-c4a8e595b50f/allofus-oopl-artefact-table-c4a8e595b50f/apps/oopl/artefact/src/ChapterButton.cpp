//
//  ChapterButton.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 23/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "ChapterButton.h"

ChapterButton::ChapterButton(){
    UIElement::UIElement();
    alpha = 0;
    doStayOpen = true;
    timeOpening=.5;
    timeClosing=.5;
    isPressed = false;
	image = NULL;
}

void ChapterButton::setup(ofImage* image) {
    enableMouseEvents();
    this->image = image;
	
}

void ChapterButton::update() {
    UIElement::update();
}

void ChapterButton::draw() {
    UIElement::draw();

    if (showProgress > 0) {
        alpha = showProgress;
        // draw image
        //ofEnableAlphaBlending();
        ofSetColor(255, 255, 255, 255*alpha);
        if (isPressed) {
            if (debug){
                ofSetColor(200, 0, 0, 255*alpha);
                ofRect(x, y, width, height);
            }
            ofSetColor(100, 100, 100, 255*alpha);
            if (image!=NULL) image->draw(x, y, width, height);
        } else {
            if (debug){
                ofSetColor(150, 0, 0, 255*alpha);
                ofRect(x, y, width, height);
            }
            ofSetColor(255, 255, 255, 255*alpha);
            if (image!=NULL) image->draw(x, y, width, height);
        }
    }
	ofSetColor(255);
}

//////////////////////////////////////////////////////////////////////////////////
// oF event handlers
//////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////

