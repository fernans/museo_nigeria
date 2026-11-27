//
//  SlideShowModel.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 20/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"
#include "ChapterModel.h"

class SlideShowModel {
public:
	string title, body;
    string buttonLabel;
    string year;
	int colour;
    ofImage* mask;
	ofImage* contentsImageBg;
	ofImage* gradientBg;
	ofImage* gradientDetailBg;
	ofImage* arrow;
    vector<SlideModel> slideModels;
    vector<ChapterModel> chapterModels;

    SlideModel* getSlide(int i){
        return &slideModels[i];
    }

	ChapterModel* getChapter(int i){
        return &chapterModels[i];
    }

    
private:
};