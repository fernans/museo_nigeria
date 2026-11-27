//
//  Assets.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 14/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "Fonts.h"

class Assets {
public:
    Assets(){}
	void setup(){
        fonts.setup();
        imageShadow.loadImage("images/ui/bg.png");
		imageMask.loadImage("images/ui/mask.jpg");
		playButton.loadImage("images/ui/zoomAndPlay/play off.png");
		playButtonPressed.loadImage("images/ui/zoomAndPlay/play on.png");
		zoomButton.loadImage("images/ui/zoomAndPlay/zoom off.png");
		zoomButtonPressed.loadImage("images/ui/zoomAndPlay/zoom on.png");
		contentsImageBg.loadImage("images/ui/chapterImages/image_300x370.png");
		contentsArrow.loadImage("images/ui/chapterImages/arrow.png");
		glowDetail.loadImage("images/ui/gradientbg/glow_detail.png");
		glowLanding.loadImage("images/ui/gradientbg/glow_landing.png");
    }
	void update(){}
	void draw(){}
	void exit(){}
	Fonts fonts;
    ofImage imageShadow;
	ofImage imageMask;
    ofImage playButton, playButtonPressed;
    ofImage zoomButton, zoomButtonPressed;
	ofImage contentsImageBg, contentsArrow;
	ofImage glowDetail, glowLanding;
private:
    
};