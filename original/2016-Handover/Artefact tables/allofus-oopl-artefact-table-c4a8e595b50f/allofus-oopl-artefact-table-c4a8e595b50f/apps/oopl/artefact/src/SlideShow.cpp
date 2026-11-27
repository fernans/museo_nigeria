//
//  SlideShow.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "SlideShow.h"
#include "LayoutEvent.h"

SlideShow::SlideShow() {
    index = -1;
	isShowingContents = true;
	isOpen = false;
}

void SlideShow::setup(SlideShowModel* model, SlideParams* slideParams) {
	this->model = model;
	this->slideParams = slideParams;
    int n = model->slideModels.size();
    slides.assign(n, Slide());
	ofLogVerbose() << "\n\nSlideShow::setup " << model->title << " with " << n;
    for (int i =0; i<n; i++) {
        slides[i].setup( model->getSlide(i), slideParams);
    }
	contentsSlide.setup(model, slideParams);
	title.setup(slideParams->titleParams, model->title);
	int copySpace = 84;
    title.setPos(copySpace, copySpace*2);
}


void SlideShow::refreshParams(SlideParams* slideParams){
	this->slideParams = slideParams;
	contentsSlide.refreshParams(slideParams);
	title.refreshParams(slideParams->titleParams);
    for (int i =0; i<slides.size(); i++) {
        slides[i].refreshParams(slideParams);
    }
}

bool SlideShow::isVideoPlaying(){
	bool isVideoPlaying = false;
	if (index > -1) isVideoPlaying = slides[index].isVideoPlaying();
	return isVideoPlaying;
}

void SlideShow::update() {
	contentsSlide.update();
    for (int i =0; i<slides.size(); i++) {
        slides[i].update();
    }
	title.update();
}

void SlideShow::draw() {
	if (isOpen) {
		//ofSetColor(255);
		//if (isShowingContents) model->gradientBg->draw(0,0);
		// TODO: this asset is wrong: too white!
		//else model->gradientDetailBg->draw(0,0);
	}
	contentsSlide.draw();
	title.draw();
    for (int i =0; i<slides.size(); i++) {
        slides[i].draw();
    }
}

void SlideShow::exit() {
}


void SlideShow::open(){
	if (!isOpen) {
		isOpen = true;
		// update colours
		slideParams->titleParams->textColour.setHex(model->colour);
		slideParams->subtitleParams->bgColour.setHex(model->colour);
		slideParams->bodyInvBlockParams->bgColour.setHex(model->colour);
		refreshParams(slideParams);
		for (int i =0; i<slides.size(); i++) {
			slides[i].pos = ofVec3f(ofGetWidth()*.5+400,ofGetHeight()*.5,0);
		}
		checkArrows();
		showContents();
		title.show();
	}
}

void SlideShow::close(){
	if (isOpen) {
		isOpen = false;
		if (isShowingContents) showContents(false);
		else {
			if (index == -1) return;
			slides[index].close();
		}
		index = -1;
		title.hide();
	}
}

void SlideShow::next(){
	ofLogVerbose() << "SlideShow::next current index is " << index << "/" << slides.size();
	int n = slides.size();
    if (index < n) {
		if (isShowingContents)
			showContents(false);
		else
			slides[index].close();
		index++;
		ofLogVerbose() << " now open: " << index;
        slides[index].open();
    }
    checkArrows();
}

void SlideShow::previous(){
    if (index > 0) {
        slides[index].close(true);
        index--;
        slides[index].open(true);
    }
	else if (index == 0){
		slides[index].close(true);
		showContents();
	}
    checkArrows();
}

void SlideShow::goToSlide(int i){
	int n = slides.size();
	// slight hack but -1 now corresponds to the contents page
	// so lets check for that first
	if (i == -1) {
		if (index < n && index >= 0) slides[index].close();
		showContents();
	}
	else if (i < n && i >= 0) {
		if (isShowingContents) showContents(false);
        else slides[index].close();
        index = i;
        slides[index].open();
    }
    checkArrows();


}

//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////

void SlideShow::checkArrows(){
	int n = slides.size()-1;
    if (index < n && index >= 0) {
        LayoutEvent args(LayoutEvent::ARROWS_SHOW_RIGHT);
        ofNotifyEvent(LayoutEvent::events, args);
    } else {
        LayoutEvent args(LayoutEvent::ARROWS_HIDE_RIGHT);
        ofNotifyEvent(LayoutEvent::events, args);
    }
    
    if (index >= 0) {
        LayoutEvent args(LayoutEvent::ARROWS_SHOW_LEFT);
        ofNotifyEvent(LayoutEvent::events, args);
    } else {
        LayoutEvent args(LayoutEvent::ARROWS_HIDE_LEFT);
        ofNotifyEvent(LayoutEvent::events, args);
    }
}

void SlideShow::showContents(bool show){
	if (show) {
		contentsSlide.open(ofVec3f(ofGetWidth()*.5,ofGetHeight()*.5,0));
		isShowingContents = true;
		index = -1;
        LayoutEvent args(LayoutEvent::CONTENTS_BUTTON_HIDE);
        ofNotifyEvent(LayoutEvent::events, args);
	}
	else {
		contentsSlide.close(ofVec3f(ofGetWidth()*.5-400,ofGetHeight()*.5,0));
		isShowingContents = false;
        LayoutEvent args(LayoutEvent::CONTENTS_BUTTON_SHOW);
        ofNotifyEvent(LayoutEvent::events, args);
	}
}

void SlideShow::openSlide(int i){

}
void SlideShow::closeSlide(int i){

}