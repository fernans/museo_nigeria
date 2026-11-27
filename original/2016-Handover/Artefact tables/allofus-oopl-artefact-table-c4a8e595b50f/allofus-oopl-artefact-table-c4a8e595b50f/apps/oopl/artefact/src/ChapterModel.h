//
//  ChapterModel.h
//  artefact
//

#pragma once
#include "ofMain.h"
#include "Assets.h"

class ChapterModel {
public:
	string title;
    ofImage image;
    int firstSlideIndex;
    
    ChapterModel() {
		firstSlideIndex = -1;
    }
    
    string toString(){
        return title;
    }
    
private:
};