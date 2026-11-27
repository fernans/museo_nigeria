//
//  SlideShow.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "Slide.h"
#include "ContentsSlide.h"
#include "SlideShowModel.h"

class SlideShow {
public:
    SlideShow();
	void setup(SlideShowModel* model, SlideParams* slideParams);
	void refreshParams(SlideParams* slideParams);
	void update();
	void draw();
	void exit();
    
    void open();
    void close();
    void next();
    void previous();
	void goToSlide(int i);

	bool isVideoPlaying();
    
    vector<Slide> slides;
	ContentsSlide contentsSlide;
    
private:
	SlideShowModel* model;
	SlideParams* slideParams;
	bool isShowingContents;
	bool isOpen;
    int index;
	TextBlock title;
    void checkArrows();
	void showContents(bool show = true);

	void openSlide(int i);
	void closeSlide(int i);
};