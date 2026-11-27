//
//  TextBlock.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 14/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "TextBlock.h"

TextBlock::TextBlock() {
    UIElement::UIElement();
	layout = NULL;
    // defaults
    setDefaults();
}

void TextBlock::setDefaults(){
    // params
    params = NULL;
    // text block stuff
    alpha = 1;
    text = "";
    doStayOpen = true;
}

void TextBlock::refresh(){
    if (params == NULL || layout == NULL){
        //ofLogWarning("text block params are NULL in TextBlock::refresh");
        return;
    }
    textWidth = params->maxWidth - (params->paddingH*2);
    
    if (params->font!=NULL && params->font->isLoaded()){
        layout->SetFont(params->font->font);
        layout->SetLineLength(textWidth);
        layout->SetAlignment(params->align);
        FTBBox box = layout->BBox(text.c_str());
        float upperX = box.Upper().Xf();
        float upperY = box.Upper().Yf();
        float lowerX = box.Lower().Xf();
        float lowerY = box.Lower().Yf();
        fontOffsetY = box.Upper().Yf();
        fontOffsetX = box.Lower().Xf();
        textBoundsRect.set(params->paddingH, params->paddingV, upperX-lowerX, (lowerY-upperY)*-1);
        width = textBoundsRect.width + (params->paddingH*2);
        height = textBoundsRect.height + (params->paddingV*2);
        // TODO: render into fbo and draw that instead?
    } else {
        ofLogWarning("text block params->font is not loaded in TextBlock::refresh");
    }
}

void TextBlock::show(){
    UIElement::show();
}

void TextBlock::setup(TextBlockParams* params, string text) {
	if (layout == NULL)
		layout = new FTSimpleLayout();
    this->params = params;
    this->text = text;
    refresh();
}

TextBlock::~TextBlock(){
	layout = NULL;
}


void TextBlock::refreshParams(TextBlockParams* params){
    this->params = params;
    refresh();
}

void TextBlock::draw() {
    if (params == NULL || params->font==NULL || !params->font->isLoaded()){
        ofLogWarning("text block params are NULL or font is not defined in TextBlock::draw");
        return;
    }
    UIElement::draw();
    alpha = showProgress;
    if (alpha > 0) {
        
        // set position
        ofPushMatrix();
        glTranslatef(position.x, position.y, 0);
        ofEnableAlphaBlending();
        
        // draw bg
        ofSetColor(255*params->bgColour.r, 255*params->bgColour.g, 255*params->bgColour.b, 255*alpha*params->bgColour.a);
        ofRect(0, 0, width, height);
        
        // draw useful debug stuff
        if (params->drawDebug){
            // text max area
            ofSetColor(100, 0, 0, 255*alpha);
            ofRect(textBoundsRect.x, textBoundsRect.y, textWidth, textBoundsRect.height);
            // text current bounding box
            ofSetColor(0, 100, 0, 255*alpha);
            ofRect(textBoundsRect);
            // origin
            ofSetColor(200, 200, 0);
            ofCircle(0, 0, 3);
            // bounding box info
            //ofSetColor(200, 200, 255);
            //ofDrawBitmapString("x: " + ofToString(textBoundsRect.x) + ", y: " + ofToString(textBoundsRect.y) + ", w: " + ofToString(textBoundsRect.width) + ", h: " + ofToString(textBoundsRect.height), 0,0);
        }
        
        // draw label
        ofEnableAlphaBlending();
        ofSetColor(params->textColour.r*255, params->textColour.g*255, params->textColour.b*255, params->textColour.a*255*alpha);
        glPushMatrix();
        // compensate for font baseline offset
        glTranslatef(fontOffsetX, fontOffsetY, 0);
        // compensate for padding
        glTranslatef(params->paddingH, params->paddingV, 0);
        // flip y for FTGL rendering
        glScalef(1,-1,1);
		if (layout != NULL)
			layout->Render(text.c_str());
        glPopMatrix();
        ofPopMatrix();
    }
}

