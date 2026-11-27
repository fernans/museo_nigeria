//
//  Content.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 14/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "Assets.h"
#include "ContentModel.h"
#include "Slide.h"

class Content {
public:
    Content(){}
    
	void setup(ofxXmlSettings *xml){
        assets.setup();
        model.setup(xml, &assets);
		// Set the default paramaters for slide text blocks
        slideParams.titleParams = &assets.fonts.titleBlockParams;
		slideParams.subtitleParams = &assets.fonts.subTitleBlockParams;
        slideParams.bodyParams = &assets.fonts.bodyBlockParams;
		slideParams.captionParams = &assets.fonts.captionBlockParams;
		slideParams.bodyInvBlockParams = &assets.fonts.bodyInvBlockParams;
    }
	void update(){}
	void draw(){}
	void exit(){}
	
    Assets assets;
    ContentModel model;
    SlideParams slideParams;
    
private:
    
};