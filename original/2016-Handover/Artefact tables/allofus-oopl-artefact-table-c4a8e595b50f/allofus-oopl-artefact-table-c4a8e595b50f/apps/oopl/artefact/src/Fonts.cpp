//
//  Fonts.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 14/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "Fonts.h"

Fonts::Fonts() {
    setDefaults();
}

void Fonts::setDefaults(){
    
    // font defaults:
    // letterSpacing = 1
    // spaceSize = 1
    // lineHeight = fontsize * 1.43f
    
    // title
    titleProps.size = 38;
    titleProps.lineHeight = titleProps.size * 1.43f;
    titleProps.letterSpacing = 1;
    titleProps.spaceSize = 1;
    // body
    bodyProps.size = 14;
    bodyProps.lineHeight = bodyProps.size * 1.43f;
    bodyProps.letterSpacing = 1;
    bodyProps.spaceSize = 1;
	// subtitle, used for individual slide titles
	subTitleProps.size = 18;
    subTitleProps.lineHeight = subTitleProps.size * 1.43f;
    subTitleProps.letterSpacing = 1;
    subTitleProps.spaceSize = 1;
	// captions, shown under images
	captionProps.size = 10;
    captionProps.lineHeight = captionProps.size * 1.43f;
    captionProps.letterSpacing = 1;
    captionProps.spaceSize = 1;
    
    tableTitleProps.size = 40;
    tableTitleProps.lineHeight = bodyProps.size * 1.43f;
    tableTitleProps.letterSpacing = 1;
    tableTitleProps.spaceSize = 1;
    
    tableDateProps.size = 26;
    tableDateProps.lineHeight = bodyProps.size * 1.43f;
    tableDateProps.letterSpacing = 1;
    tableDateProps.spaceSize = 1;
    
    buttonLabelProps.size = 16;
    buttonLabelProps.lineHeight = buttonLabelProps.size * 1.43f;
    buttonLabelProps.letterSpacing = 1;
    buttonLabelProps.spaceSize = 1;
    
	// set fonts on text block paramters
    titleBlockParams.font = &titleFont;
    bodyBlockParams.font = &bodyFont;
	bodyBlockParams.bgColour.set(1.0, 1.0, 1.0, 0.0);

	subTitleBlockParams.font = &subTitleFont;
	subTitleBlockParams.bgColour.set(0.1, 0.1, 0.1);
	subTitleBlockParams.textColour.set(1.0, 1.0, 1.0);
	subTitleBlockParams.maxWidth = 400;
	subTitleBlockParams.drawDebug = false;

	captionBlockParams.font = &captionFont;
	captionBlockParams.bgColour.setHex(0xf6f6f6);
	captionBlockParams.textColour.set(0.0, 0.0, 0.0);
	captionBlockParams.maxWidth = 400;
	captionBlockParams.drawDebug = false;

	bodyInvBlockParams.font = &bodyFont;
	bodyInvBlockParams.bgColour.set(0.1, 0.1, 0.1);
	bodyInvBlockParams.textColour.set(1.0, 1.0, 1.0);
	bodyInvBlockParams.maxWidth = 1038;
	bodyInvBlockParams.drawDebug = false;
}

void Fonts::setupFonts(){
    
    // loadFont default (without dpi)
    // - non-full char set
    // - anti aliased
    // - 96 dpi:
	// loadFont(string filename, int fontsize, bool _bAntiAliased=true, bool _bFullCharacterSet=false, bool makeContours=false, float simplifyAmt=0.3, int dpi=0);
    
    // title
    titleFont.loadFont("fonts/AG Book Stencil.ttf", titleProps.size);
    //titleFont.setLineHeight(titleProps.lineHeight);
    //titleFont.setLetterSpacing(titleProps.letterSpacing);
    //titleFont.setSpaceSize(titleProps.spaceSize);
    
    // body
    bodyFont.loadFont("fonts/HelveticaNeueBold.ttf", bodyProps.size);
    //bodyFont.setLineHeight(bodyProps.lineHeight);
    //bodyFont.setLetterSpacing(bodyProps.letterSpacing);
    //bodyFont.setSpaceSize(bodyProps.spaceSize);

	subTitleFont.loadFont("fonts/AG Book Stencil.ttf", subTitleProps.size);
	captionFont.loadFont("fonts/HelveticaNeueBold.ttf", captionProps.size);
    
    
    // slide show title
    tableTitle.loadFont("fonts/AG Book Stencil.ttf", tableTitleProps.size);
    //tableTitle.setLineHeight(tableTitleProps.lineHeight);
    //tableTitle.setLetterSpacing(tableTitleProps.letterSpacing);
    //tableTitle.setSpaceSize(tableTitleProps.spaceSize);
    
    // slide show date
    tableDate.loadFont("fonts/AG Book Stencil.ttf", tableDateProps.size);
    //tableDate.setLineHeight(tableDateProps.lineHeight);
    //tableDate.setLetterSpacing(tableDateProps.letterSpacing);
    //tableDate.setSpaceSize(tableDateProps.spaceSize);
    
    buttonLabelFont.loadFont("fonts/AG Book Stencil.ttf", buttonLabelProps.size);
    //buttonLabelFont.setLineHeight(buttonLabelProps.lineHeight);
    //buttonLabelFont.setLetterSpacing(buttonLabelProps.letterSpacing);
    //buttonLabelFont.setSpaceSize(buttonLabelProps.spaceSize);
    
}

void Fonts::setup() {
    setupFonts();
}

void Fonts::update() {
}

void Fonts::draw() {
}

void Fonts::exit() {
}

