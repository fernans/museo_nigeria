//
//  ContentModel.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "ContentModel.h"

int colours[5] = {0x21a99c, 0xc0b61d, 0xe87542, 0x3c99c5, 0x8784cd};

ContentModel::ContentModel() {
}

void ContentModel::setup(ofxXmlSettings* xml, Assets* assets) {
    
    ofLogVerbose("\n\nParsing XML content in ContentModel::setup");
    string mediaRoot = "content/media/";
	xml->pushTag("content");
    
    
    // Slideshow title and date
    title =  xml->getValue("title", "TITLE NOT SET");
    date =  xml->getValue("date", "DATE NOT SET");
    
    
    // Slideshows
    // get number of slideshows
	xml->pushTag("slideshows");
	slideShowCount = xml->getNumTags("slideshow");
    ofLogVerbose("number of slideshows: " + ofToString(slideShowCount));
    // assign and populate slideshows
    slideShowModels.assign(slideShowCount, SlideShowModel());
    // to hold the media paths
    string mediaDir, path, type;
	int chapterSlideIndex = 0;
    
    // loop over slideshows
    for(int i = 0; i < slideShowCount; i++){
        mediaDir = mediaRoot + xml->getAttribute("slideshow", "mediapath", "PATH NOT SET", i);
        xml->pushTag("slideshow", i);
        
        // slide show, set title
        SlideShowModel& slideShow = slideShowModels[i];
        slideShow.title = xml->getValue("title", "TITLE NOT SET");
        slideShow.body = xml->getValue("body", "BODY NOT SET");
		slideShow.mask = &assets->imageMask;
		slideShow.contentsImageBg = &assets->contentsImageBg;
		slideShow.gradientBg = &assets->glowLanding;
		slideShow.gradientDetailBg = &assets->glowDetail;
		slideShow.arrow = &assets->contentsArrow;

		slideShow.colour = colours[i];

        slideShow.buttonLabel = xml->getValue("buttonLabel", "BUTTON LABEL NOT SET");
        ofLogVerbose(" - slideshow: " + slideShow.title );
		chapterSlideIndex = 0;

		// chapters
		int chapterCount = xml->getNumTags("chapter");
		slideShow.chapterModels.assign(chapterCount, ChapterModel());
        ofLogVerbose("   number of chapters: " + ofToString(chapterCount));
		for (int chapterI = 0; chapterI < chapterCount; chapterI++)
		{
			xml->pushTag("chapter", chapterI);
			// assign and populate chapter
			ChapterModel& chapter = slideShow.chapterModels[chapterI];
			chapter.title = xml->getValue("title", "TITLE NOT SET");
			chapter.firstSlideIndex = chapterSlideIndex;
			path = mediaDir + xml->getAttribute("image", "src", "Chapter IMAGE SRC NOT SET");
			chapter.image.loadImage(path);
			ofLogVerbose("      - chapter: " + chapter.title + " first slide: " + ofToString(chapterSlideIndex));
        
			// assign and populate slides
			//xml->pushTag("slides");
			int slideCount = xml->getNumTags("slide");
			//slideShow.slideModels.assign(slideCount, SlideModel());
			ofLogVerbose("      number of slides: " + ofToString(slideCount));

			for(int j = 0; j < slideCount; j++){
            
				// slide type
				type = xml->getAttribute("slide", "type", "TYPE NOT SET", j);
				xml->pushTag("slide", j);
            
				// assign and populate slide
				SlideModel slide;
				//SlideModel& slide = slide;
				slide.layout = SlideModel::LAYOUT_TITLE_LEFT;
				slide.title = xml->getValue("title", "TITLE NOT SET");
				slide.subTitle = xml->getValue("subtitle", "SUBTITLE NOT SET");
				slide.year = xml->getValue("keydates", "DATE NOT SET");
				slide.body = xml->getValue("body", "BODY NOT SET");
				slide.caption = xml->getValue("caption", "CAPTION NOT SET");
				slide.shadow = &assets->imageShadow;
				slide.assets = assets;
            
				// Add test Lorem Ipsum
				//if (slide.body != "")
					//slide.body += "\n \nLorem ipsum dolor sit amet, consectetur adipisicing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.";
            
				// check for image/video content
				if (type == "image") {
					slide.type = SlideModel::TYPE_IMAGE;
					path = mediaDir + xml->getAttribute("image", "src", "Slide IMAGE SRC NOT SET");
					slide.icon = &assets->zoomButton;
					slide.iconPressed = &assets->zoomButtonPressed;
					slide.image.loadImage(path);
				}
				else if (type == "video") {
					slide.type = SlideModel::TYPE_VIDEO;
					path = mediaDir + xml->getAttribute("video", "src", "Slide video VIDEO SRC NOT SET");
					slide.video.loadMovie(path);
					path = mediaDir + xml->getAttribute("image", "src", "Slide video IMAGE SRC NOT SET");
					slide.icon = &assets->playButton;
					slide.iconPressed = &assets->playButtonPressed;
					slide.image.loadImage(path);
				}
				else if (type == "audio") {
					slide.type = SlideModel::TYPE_AUDIO;
					path = mediaDir + xml->getAttribute("audio", "src", "AUDIO SRC NOT SET");
					slide.audio.loadSound(path);
					path = mediaDir + xml->getAttribute("image", "src", "Slide audio IMAGE SRC NOT SET");
					slide.icon = &assets->playButton;
					slide.iconPressed = &assets->playButtonPressed;
					slide.image.loadImage(path);
				}
				// log
				ofLogVerbose("         - slide: " + slide.title );
				ofLogVerbose("           type: " +  type );
				// push the new slide
				slideShow.slideModels.push_back(slide);
				chapterSlideIndex++;
				// pop slide
				xml->popTag();
			} // end slide loop
			
			ofLogVerbose("      slide models size: " + ofToString(slideShow.slideModels.size()));

        
			// pop chapter
			xml->popTag();

		}

        // pop slideshow
        xml->popTag();
    }
    
    // slideshows
    xml->popTag();
    // content
    xml->popTag();
    
    ofLogVerbose("\n\nDone parsing XML content in ContentModel::setup\n\n");
}

void ContentModel::update() {
}

void ContentModel::draw() {
}

void ContentModel::exit() {
}


vector<SlideShowModel>& ContentModel::getSlideShows(){
    return slideShowModels;
}


SlideShowModel* ContentModel::getSlideShow(int i){
    if (i>=0 && i<slideShowModels.size())
        return &slideShowModels[i];
    else
        return NULL;
}

//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////

