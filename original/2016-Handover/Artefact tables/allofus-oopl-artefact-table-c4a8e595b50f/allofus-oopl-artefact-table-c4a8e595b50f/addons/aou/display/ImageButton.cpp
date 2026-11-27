//
//  ImageButton.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 23/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "ImageButton.h"

ImageButton::ImageButton(){
    UIElement::UIElement();
    alpha = 0;
    doStayOpen = true;
    timeOpening=.5;
    timeClosing=.5;
    isPressed = false;
    label = "";
    labelFont = NULL;
	isSelected = false;
	//debug = true;
    //labelColour.set(255);
    //labelColourPressed.set(255);
}

void ImageButton::setup(string imgPath, string imgOverPath) {
    enableMouseEvents();
    this->imgPath = imgPath;
    this->imgOverPath = imgOverPath;
    
    if (imgPath != "") {
        image.loadImage(imgPath);
        setSize(image.width, image.height);
    } else {
        setSize(20, 20);
    }
    if (imgOverPath != "") imageOver.loadImage(imgOverPath);
    
    if (labelFont!=NULL){
        textBlock.init(*labelFont);
        textBlock.setText(label);
        textBlock.setColor(255,255,255,255);
        textBlock.wrapTextX(image.width);
    }
}

void ImageButton::update() {
    UIElement::update();
}

void ImageButton::draw() {
    
    UIElement::draw();
    if (showProgress > 0) {
        alpha = showProgress;
        
        // draw image
        //ofEnableAlphaBlending();
        ofSetColor(255, 255, 255, 255*alpha);
        
		if ((isPressed && isEnabled) || isSelected) {
            if (debug){
                ofSetColor(200, 0, 0, 255*alpha);
                ofRect(x, y, width, height);
            }
            ofSetColor(255, 255, 255, 255*alpha);
            if (imgOverPath!="") imageOver.draw(x, y);
            else if (imgPath!="") image.draw(x, y);
        } else {
            if (debug){
                ofSetColor(150, 0, 0, 255*alpha);
                ofRect(x, y, width, height);
            }
            ofSetColor(255, 255, 255, 255*alpha);
            if (imgPath!="") image.draw(x, y);
        }
        drawLabel();
        
    }
}

void ImageButton::drawLabel() {
    if (label==""||labelFont==NULL) return;
    
    float vCorrection =  textBlock.defaultFont.getLineHeight() - (float)textBlock.defaultFont.getSize();
    
    if (isPressed || isSelected) {
        ofSetColor(labelColourPressed.r, labelColourPressed.g, labelColourPressed.b, labelColourPressed.a*alpha);
    } else {
        ofSetColor(labelColour.r, labelColour.g, labelColour.b, labelColour.a*alpha);
    }
    int labelX = x + getWidth() * 0.5;
	int labelY = y + 5 + (getHeight() * 0.5) - (textBlock.getHeight() * 0.5);
    textBlock.drawCenter(labelX, labelY);
}

void ImageButton::exit() {
}

//////////////////////////////////////////////////////////////////////////////////
// oF event handlers
//////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////

