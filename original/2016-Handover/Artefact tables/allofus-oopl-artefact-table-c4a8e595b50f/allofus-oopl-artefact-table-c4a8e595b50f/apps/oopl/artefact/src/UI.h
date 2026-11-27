//
//  UI.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 23/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"
#include "ImageButton.h"
#include "SlideShowEvent.h"
#include "Content.h"
#include "UIElementEvent.h"
#include "LayoutEvent.h"

class UI {
public:
    UI();
    
	void setup(Content* content);
	void update();
	void draw();
	void exit();
	
	void keyPressed(int key);
	void mouseDragged(int x, int y, int button);
	void mousePressed(int x, int y, int button);
	void mouseReleased(int x, int y, int button);
	void windowResized(int w, int h);
    
private:
    
    void onLayoutEvent(LayoutEvent& e);
    void onSlideShowEvent(SlideShowEvent& e);
    void onLeftArrowPress(UIElementEvent& e);
    void onRightArrowPress(UIElementEvent& e);
    void onNavButtonPress(UIElementEvent& e);
    void onCloseButtonPress(UIElementEvent& e);
	void onContentsButtonPress(UIElementEvent& e);
    
    
    Content* content;
    
    ofImage navBar;
    ImageButton leftArrow, rightArrow;
    vector<ImageButton> navButtons;
    float buttonsWidth;
    
    TextBlock title, date;
    TextBlockParams titleParams, dateParams;
    
    ImageButton closeButton;
    ImageButton playButton;
    ImageButton contentsButton;
    
    float arrowPadH;
	int buttonCount;
    
};