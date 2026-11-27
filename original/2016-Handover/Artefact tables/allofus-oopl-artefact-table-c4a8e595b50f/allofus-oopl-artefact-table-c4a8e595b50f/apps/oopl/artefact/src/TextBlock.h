//
//  TextBlock.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 14/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "UIElement.h"
#include "ofxFTGLFont.h"


struct TextBlockParams {
    TextBlockParams(){
        font = NULL;
        textColour = ofFloatColor(0,0,0,1);
        bgColour = ofFloatColor(1,1,1,1);
        paddingH = 20;
        paddingV = 20;
        maxWidth = 800;
        drawDebug = true;
        align = FTGL::ALIGN_LEFT;
    }
    ofFloatColor textColour, bgColour;
    float paddingH, paddingV;
    float maxWidth;
    bool drawDebug;
    ofxFTGLFont* font;
    FTGL::TextAlignment align;
};


class TextBlock : public UIElement  {
public:
    
    float alpha;
    string text;
    FTSimpleLayout* layout;
    TextBlockParams* params;
    float width, height;
    ofRectangle textBoundsRect;
    
    TextBlock();
	~TextBlock();
    void setDefaults();
    void refresh();
    void show();
	void setup(TextBlockParams* params, string text);
    void refreshParams(TextBlockParams* params);
	void draw();
	
    
private:
    float textWidth;
    float fontOffsetX, fontOffsetY;
    
};