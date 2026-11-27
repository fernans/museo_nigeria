//
//  ContentsSlide.h
//  artefact
//

#pragma once
#include "Slide.h"
#include "SlideShowModel.h"
#include "ChapterButton.h"

class ContentsSlide: public Slide {
public:
	ContentsSlide();
	void setup(SlideShowModel* model, SlideParams* params);
	void refreshParams(SlideParams* params);
	void update();
	void draw();
	void open(ofVec3f p);
    void close(ofVec3f p);
    
private:
	void onChapterButtonPress(UIElementEvent& e);
	SlideShowModel* slideShowModel;
	void updateLayout();
	ChapterButton images[4];
	TextBlock imageTitles[4];

	ofImage* mask;
	ofFbo fbo;
	ofFbo maskFbo;
	ofShader shader;

};