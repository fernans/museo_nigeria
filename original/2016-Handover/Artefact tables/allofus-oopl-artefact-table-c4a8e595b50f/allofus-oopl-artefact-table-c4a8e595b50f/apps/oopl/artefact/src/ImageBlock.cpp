//
//  ImageBlock.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 20/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "ImageBlock.h"

ImageBlock::ImageBlock() {
    UIElement::UIElement();
    image = NULL;
    shadow = NULL;
	rotation = 0;
	isPressed = false;
    // defaults
    setDefaults();
}

void ImageBlock::setDefaults(){
    alpha = 0;
    doStayOpen = true;
}

void ImageBlock::refresh(){
}

void ImageBlock::setup(ofImage* image, ofImage* shadow) {
	enableMouseEvents();
    this->image = image;
    this->shadow = shadow;
    // TODO: paramterise maxW and maxH?
    float maxW = 608;
    float maxH = 464;
    float scale = 1;
    if (image->getWidth()>maxW) {
        scale = maxW/image->getWidth();
	}
    if (image->getHeight()>maxH) {
        float scaleh = maxH/image->getHeight();
		if (scaleh < scale) scale = scaleh;
    }
    width = image->getWidth()*scale;
    height = image->getHeight()*scale;
    
    border = 0;
    
    refresh();
}

void ImageBlock::draw() {
    if (image == NULL){
        ofLogWarning("image is NULL in ImageBlock::draw");
        return;
    }
    UIElement::draw();
    alpha = showProgress;
    if (alpha > 0) {
        // draw image
        ofSetColor(255, 255, 255, 255*alpha);
        image->draw(position.x + border, position.y + border, width, height);
    }
	if (debug) {
		drawDebug();
	}
}

void ImageBlock::drawDebug(){
	if (_mouseOver || isPressed) {
		if (!isPressed) ofNoFill();
		else ofFill();
		ofSetColor(255,0,0);
		//ofRect(position.x + border + hitOffset.x, position.y + border + hitOffset.y, width + hitOffset.x, height + hitOffset.y);
		ofRect(hitRect);
		ofFill();
		ofSetColor(255);
	}
}