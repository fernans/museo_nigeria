//
//  ContentModel.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"
#include "SlideModel.h"
#include "SlideShowModel.h"
#include "Assets.h"
#include "ofxXmlSettings.h"

class ContentModel {
public:
    ContentModel();
	void setup(ofxXmlSettings* xml, Assets* assets);
	void update();
	void draw();
	void exit();
    vector<SlideShowModel>& getSlideShows();
    SlideShowModel* getSlideShow(int i);
    string title;
    string date;
	int slideShowCount;
private:
    vector<SlideShowModel> slideShowModels;
};