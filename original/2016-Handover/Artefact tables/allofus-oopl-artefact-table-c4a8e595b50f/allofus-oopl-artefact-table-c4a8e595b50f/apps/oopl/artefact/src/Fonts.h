//
//  Fonts.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 14/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"
#include "TextBlock.h"
#include "ofxFTGLFont.h"

struct FontProps {
    float size;
    float lineHeight;
    float letterSpacing;
    float spaceSize;
};

class Fonts {
public:
    Fonts();
    void setDefaults();
	void setup();
    void setupFonts();
	void update();
	void draw();
	void exit();
	
    ofxFTGLFont titleFont;
	ofxFTGLFont subTitleFont;
	ofxFTGLFont captionFont;
    ofxFTGLFont bodyFont;
    ofxFTGLFont tableTitle;
    ofxFTGLFont tableDate;
    ofxFTGLFont buttonLabelFont;
    
    FontProps titleProps, bodyProps, subTitleProps, captionProps, tableTitleProps, tableDateProps, buttonLabelProps;
    
	// TextBlockParams define layout and sizing for text blocks
	// fonts are specified in Fonts.cpp
	// Other properties are exposed via the GUI
    TextBlockParams titleBlockParams, bodyBlockParams, bodyInvBlockParams, subTitleBlockParams, captionBlockParams;
    
private:
    
};