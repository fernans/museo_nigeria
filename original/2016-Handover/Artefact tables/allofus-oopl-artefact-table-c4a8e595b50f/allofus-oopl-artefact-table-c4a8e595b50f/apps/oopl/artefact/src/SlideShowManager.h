//
//  SlideShowManager.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once

#include "SlideShow.h"
#include "Content.h"
#include "SlideShowEvent.h"
#include "LayoutEvent.h"
#include "TextBlock.h"

class SlideShowManager {
public:
    SlideShowManager();
    
	void setup(Content* content);
	void update();
	void draw();
	void exit();
	
    void openSlideShow(int i);
    void closeOpenSlideShows();
    void nextSlide(int i);
    void previousSlide(int i);
	void goToSlide(int slideshowI, int slideI);

	bool isVideoPlaying();
	
	void keyPressed(int key);
	void mouseDragged(int x, int y, int button);
	void mousePressed(int x, int y, int button);
	void mouseReleased(int x, int y, int button);
	void windowResized(int w, int h);
    
    vector<SlideShow> slideShows;
	int currentSlideShowI;
    
private:
    void onSlideShowEvent(SlideShowEvent& e);
    void onLayoutEvent(LayoutEvent &e);
    Content* content;
};