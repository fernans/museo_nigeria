//
//  SlideShowManager.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "SlideShowManager.h"

SlideShowManager::SlideShowManager() {
	currentSlideShowI = -1;
}

void SlideShowManager::setup(Content* content) {
    this->content = content;
    ContentModel* model = &content->model;
    int n = model->getSlideShows().size();
    slideShows.assign(n, SlideShow());
    for (int i =0; i<n; i++) {
        slideShows[i].setup(model->getSlideShow(i), &content->slideParams);
    }
    ofAddListener(SlideShowEvent::events, this, &SlideShowManager::onSlideShowEvent);
    ofAddListener(LayoutEvent::events, this, &SlideShowManager::onLayoutEvent);
}

void SlideShowManager::update() {
    for (int i =0; i<slideShows.size(); i++) {
        slideShows[i].update();
    }
}

void SlideShowManager::draw() {
    for (int i =0; i<slideShows.size(); i++) {
        slideShows[i].draw();
    }
}

void SlideShowManager::exit() {
}

//////////////////////////////////////////////////////////////////////////////////
// oF event handlers
//////////////////////////////////////////////////////////////////////////////////

void SlideShowManager::keyPressed (int key) {}

void SlideShowManager::mouseDragged(int x, int y, int button) {}

void SlideShowManager::mousePressed(int x, int y, int button) {}

void SlideShowManager::mouseReleased(int x, int y, int button) {}

void SlideShowManager::windowResized(int w, int h) {}

//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////


void SlideShowManager::onSlideShowEvent(SlideShowEvent& e){
    ofLogVerbose("SlideShowManager::onSlideShowEvent " + e.toString());
    switch (e.type) {
        case SlideShowEvent::SLIDE_SHOW_CLOSE:
            closeOpenSlideShows();
            break;
        case SlideShowEvent::SLIDE_SHOW_OPEN:
            closeOpenSlideShows();
            break;
        case SlideShowEvent::SLIDE_SHOW_OPENED:
            openSlideShow(e.slideShowIndex);
            break;
        case SlideShowEvent::SLIDE_SHOW_NEXT:
            nextSlide(currentSlideShowI);
            break;
        case SlideShowEvent::SLIDE_SHOW_PREVIOUS:
            previousSlide(currentSlideShowI);
            break;
		case SlideShowEvent::SLIDE_SHOW_GO_TO_SLIDE:
			goToSlide(currentSlideShowI, e.slideIndex);
			break;
        default:
            break;
    }
}

void SlideShowManager::onLayoutEvent(LayoutEvent &e){
    ContentModel* model = &content->model;
    for (int i =0; i<slideShows.size(); i++) {
        slideShows[i].refreshParams(&content->slideParams);
    }
}

void SlideShowManager::openSlideShow(int i){
    slideShows[i].open();
	currentSlideShowI = i;
	ofLogVerbose() << "SlideShowManager::openSlideShow " << i;
}

void SlideShowManager::closeOpenSlideShows(){
    for (int i =0; i<slideShows.size(); i++) {
        slideShows[i].close();
    }
	currentSlideShowI = -1;
}
void SlideShowManager::nextSlide(int i){
	ofLogVerbose() << "SlideShowManager::nextSlide in " << i;
    slideShows[i].next();
}
void SlideShowManager::previousSlide(int i){
    slideShows[i].previous();
}

void SlideShowManager::goToSlide(int slideshowI, int slideI){
	if (slideshowI >= 0)
		slideShows[slideshowI].goToSlide(slideI);
}

bool SlideShowManager::isVideoPlaying(){
	bool isVideoPlaying = false;
	if (currentSlideShowI >= 0)
		isVideoPlaying = slideShows[currentSlideShowI].isVideoPlaying();
	return isVideoPlaying;
}
