//
//  Slide.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 20/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "Slide.h"

Slide::Slide() {
	model = NULL;
	params = NULL;
	animateDistance = 500;
    openingDuration = 1;
}

void Slide::setup(SlideModel* model, SlideParams* params){
    
    ofLogVerbose("Slide::setup, model->title: " + model->title);
    
    this->model = model;
    this->params = params;
    this->titleParams = params->subtitleParams;
    this->bodyParams = params->bodyParams;
	this->captionParams = params->captionParams;
    
    // timings
    tweenValue = 0;
    
    // setup text blocks
    title.setup(titleParams, model->title);
    body.setup(bodyParams, model->body);
	caption.setup(captionParams, model->caption);
    
    // setup media
    image.setup(&model->image, model->shadow);
	image.name = "Slide Image " + model->title;
	ofAddListener(image.uiElementEvent, this, &Slide::onImagePress);
    if (model->type==SlideModel::TYPE_VIDEO) {
		overlay.setup(&model->video);
    }
    else {
		overlay.setup(&model->image);
	}
	ofAddListener(overlay.uiElementEvent, this, &Slide::onOverlayPress);
    
    state = STATE_CLOSED;
    
}

void Slide::refreshParams(SlideParams* params){
    this->params = params;
	this->titleParams = params->subtitleParams;
    this->bodyParams = params->bodyParams;
	this->captionParams = params->captionParams;
    title.refreshParams(titleParams);
    body.refreshParams(bodyParams);
	caption.refreshParams(captionParams);
}


void Slide::update(){
    float amt = 0.8;
    if (tween.isRunning()) {
        tweenValue = tween.update();
        //ofLogVerbose("Slide::update animation tween: " + ofToString(tweenValue));
        if (state==STATE_OPENING) {
            pos.x = ofLerp(pos.x, ofxTween::map(tweenValue, .2, 1, posFrom.x, posTo.x, true, easeQuad, ofxTween::easeInOut), amt);
            title.showProgress = ofLerp(title.showProgress, ofxTween::map(tweenValue, .4, 1, 0, 1, true, easeQuad, ofxTween::easeInOut), amt);
            body.showProgress = ofLerp(body.showProgress, ofxTween::map(tweenValue, .7, 1, 0, 1, true, easeQuad, ofxTween::easeInOut), amt);
            caption.showProgress = ofLerp(caption.showProgress, ofxTween::map(tweenValue, .6, 1, 0, 1, true, easeQuad, ofxTween::easeInOut), amt);
            image.showProgress = ofLerp(image.showProgress, ofxTween::map(tweenValue, .5, 1, 0, 1, true, easeQuad, ofxTween::easeInOut), amt);
			progress = ofxTween::map(tweenValue, .4, 1, 0, 1, true, easeQuad, ofxTween::easeInOut);
		}
        else if (state==STATE_CLOSING) {
            pos.x = ofLerp(pos.x, ofxTween::map(tweenValue, 0, 0.8, posFrom.x, posTo.x, true, easeQuad, ofxTween::easeInOut), amt);
            title.showProgress = ofLerp(title.showProgress, ofxTween::map(tweenValue, 0, 0.6, 1, 0, true, easeQuad, ofxTween::easeInOut), amt);
            body.showProgress = ofLerp(body.showProgress, ofxTween::map(tweenValue, 0, 0.6, 1, 0, true, easeQuad, ofxTween::easeInOut), amt);
            caption.showProgress = ofLerp(caption.showProgress, ofxTween::map(tweenValue, 0, 0.6, 1, 0, true, easeQuad, ofxTween::easeInOut), amt);
            image.showProgress = ofLerp(image.showProgress, ofxTween::map(tweenValue, 0, 0.6, 1, 0, true, easeQuad, ofxTween::easeInOut), amt);
			progress = ofxTween::map(tweenValue, 0, 1, 1, 0, true, easeQuad, ofxTween::easeInOut);
		}
        
        if (tween.isCompleted()) {
            tweenValue = 0;
            if (state==STATE_OPENING){
                state=STATE_OPEN;
            }
            else if (state==STATE_CLOSING){
                state=STATE_CLOSED;
            }
        } else {
            
        }
    } else {
		image.update();
	}
	overlay.update();
	if (!overlay.getIsShown()) image.isEnabled = true;

    
}

void Slide::draw(){
    if (state==STATE_CLOSED) return;

	// Draw the white background and its shadow
	int x = pos.x - (bgWidth*.5);
	bgRect = ofRectangle(x, bgY, bgWidth, bgHeight);
	// bg shadow
	ofSetColor(255, 255*progress);
	model->shadow->draw(
		bgRect.getLeft() + shadowSize,
		bgRect.getTop() + shadowSize,
		bgRect.getWidth(),
		bgRect.getHeight());
	// bg
	ofSetColor(255, 245*progress);
	ofRect(bgRect);
	ofSetColor(255, 255*progress);

	// Text
    if (model->title != "") {
		title.setPos(
			bgRect.getRight() - title.width + (border*.5),
			bgRect.getTop() + (border*.5));
		title.draw();
	}
    if (model->body != "") {
		body.setPos(
			bgRect.getLeft() + bodyPadX,
			bgRect.getTop() + bodyPadY);
		body.draw();
	}

	// Image
	if (overlay.getIsHidden()) {
		ofPushMatrix();
		// The image is rotated slightly to make it render at a jaunty angle
		//
		ofRotateZ(-4);
		model->shadow->draw(
			image.x + shadowSize,
			image.y + shadowSize,
			image.width,
			image.height);
		// Position the image
		// 20% along the width of the BG
		// centre it vertically
		//image.hitOffset.set(50, 50);
		image.setPos(
			bgRect.getLeft() + (bgRect.getWidth()*.2) - (image.width*.5),
			bgRect.getTop() + (bgRect.height*0.5) - (image.height*.5));
		image.hitRect.set(image.x + 20, image.y - 50, image.width + 40, image.height + 30);
		image.draw();
		ofPopMatrix();
		if (params->debug) image.drawDebug();
		// Draw the icon in the bottom right corner of the image
		ofSetColor(255, 255*progress);
		model->icon->draw(
			image.x + image.width + iconPadX,
			image.y + image.height + iconPadY);
	}


	// image/media caption
    if (model->caption != "") {
		caption.setPos(
			bgRect.getLeft() + (border*.5),
			image.y + image.height + captionPadY);
		model->shadow->draw(
			caption.x + shadowSize,
			caption.y + shadowSize,
			caption.width,
			caption.height);
		caption.draw();
	}

	// Overlay
	overlay.draw();

    // debug draw
	if (params->debug){
        ofSetColor(255, 0, 0);
        ofRect(pos.x-100, pos.y, 200*tweenValue, 20);
        ofSetColor(255);
    }
}

void Slide::exit(){
}


bool Slide::isVideoPlaying(){
	bool isVideoPlaying = false;
	if (model->type==SlideModel::TYPE_VIDEO && overlay.getState() == UIElement::STATE_OPEN) isVideoPlaying = true;
	return isVideoPlaying;
}

Slide::State Slide::getState(){
    return state;
}

void Slide::open(bool reverse){
    //ofLogVerbose("Slide::open " + model->title);
    state = STATE_OPENING;
    posFrom = ofVec3f(ofGetWidth()*.5+animateDistance,ofGetHeight()*.5,0);
	if (reverse) posFrom = ofVec3f(ofGetWidth()*.5-animateDistance,ofGetHeight()*.5,0);
    posTo = ofVec3f(ofGetWidth()*.5,ofGetHeight()*.5,0);
    float from = (tweenValue > 0 && tweenValue < 1) ? 1-tweenValue : 0;
    float duration = (1-from)*params->openingDuration*1000;
    tween.setParameters(1, easeLinear, ofxTween::easeOut, from, 1, duration, 0);
	image.show();
}

void Slide::close(bool reverse){
    state = STATE_CLOSING;
    posFrom = ofVec3f(ofGetWidth()*.5,ofGetHeight()*.5,0);
    posTo = ofVec3f(ofGetWidth()*.5-animateDistance,ofGetHeight()*.5,0);
	if (reverse) posTo = ofVec3f(ofGetWidth()*.5+animateDistance,ofGetHeight()*.5,0);
    float from = (tweenValue > 0 && tweenValue < 1) ? 1-tweenValue : 0;
    float duration = (1-from)*params->openingDuration*1000;
    tween.setParameters(1, easeLinear, ofxTween::easeOut, from, 1, duration, 0);
	image.hide();
	if (overlay.getState() == UIElement::STATE_OPEN) {
		overlay.hide();
		image.isEnabled = true;
	}
}



//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////

void Slide::onImagePress(UIElementEvent& e){
	ofLogNotice() << "Slide::onImagePress" << e.toString();
	if (e.type==UIElementEvent::TYPE_PRESSED) {
		image.isEnabled = false;
		overlay.timeOpening = params->openingDuration;
		overlay.show(ofRectangle(
			image.x,
			image.y,
			image.width,
			image.height));
	}
}


void Slide::onOverlayPress(UIElementEvent& e){
	if (e.type==UIElementEvent::TYPE_PRESSED) {
		if (overlay.getState() == UIElement::STATE_OPEN) {
			overlay.timeClosing = params->openingDuration;
			overlay.hide();
			image.isEnabled = true;
		}
    }
}
