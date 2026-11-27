//
//  SlideModel.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 20/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"
#include "Assets.h"

class SlideModel {
public:
    enum Type {
        TYPE_IMAGE,
        TYPE_VIDEO,
        TYPE_AUDIO,
        TYPE_NOT_SET
    };
    enum Layout {
        LAYOUT_TITLE_LEFT,
        LAYOUT_TITLE_RIGHT,
        LAYOUT_NOT_SET
    };
    Type type;
    Layout layout;
	string title, subTitle, year, body, caption;
    ofImage image;
    ofVideoPlayer video;
    ofSoundPlayer audio;
    ofImage* shadow;
	ofImage* icon;
	ofImage* iconPressed;
    Assets* assets;
    
    
    SlideModel() {
        type = TYPE_NOT_SET;
        layout = LAYOUT_NOT_SET;
        video.setLoopState(OF_LOOP_NONE);
        audio.setLoop(false);
    }
    
    string toString(){
        return title;
    }
    
private:
};