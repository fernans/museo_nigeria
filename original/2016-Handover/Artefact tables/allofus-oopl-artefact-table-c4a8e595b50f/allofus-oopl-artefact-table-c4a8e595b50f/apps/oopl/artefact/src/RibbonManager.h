//
//  RibbonManager.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "Content.h"
#include "SlideShowEvent.h"
#include "Ribbon.h"
#include "RibbonEvent.h"

class RibbonManager {
public:
    RibbonManager();
    
	void setup(Content* content);
	void update();
	void draw();
	void exit();
	
	void keyPressed(int key);
	void mouseDragged(int x, int y, int button);
	void mousePressed(int x, int y, int button);
	void mouseReleased(int x, int y, int button);
	void windowResized(int w, int h);
    
    vector<Ribbon> ribbons;
    
private:
    void onSlideShowEvent(SlideShowEvent& e);
    void onRibbonEvent(RibbonEvent& e);
    Content* content;
    
};