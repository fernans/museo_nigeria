//
//  RibbonManager.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "RibbonManager.h"
int ribbonColours[5] = {0x21a99c, 0xc0b61d, 0xe87542, 0x3c99c5, 0x8784cd};

RibbonManager::RibbonManager() {}

void RibbonManager::setup(Content* content) {
    this->content = content;
    ContentModel* model = &content->model;
    int n = model->getSlideShows().size();
    ribbons.assign(n, Ribbon());
    for (int i=0; i<ribbons.size(); i++) {
        ribbons[i].setup();
		ribbons[i].color.setHex(ribbonColours[i]);
        ribbons[i].id = i;
        ribbons[i].setOffset(ofVec3f( ofMap(i,0,ribbons.size()-1,-60,60), ofMap(i,0,ribbons.size()-1,-100,100), 0) );
    }
    ofAddListener(SlideShowEvent::events, this, &RibbonManager::onSlideShowEvent);
    ofAddListener(RibbonEvent::events, this, &RibbonManager::onRibbonEvent);
}

void RibbonManager::update() {
    for (int i=0; i<ribbons.size(); i++) {
        ribbons[i].update();
    }
}

void RibbonManager::draw() {
    for (int i=0; i<ribbons.size(); i++) {
		glPushMatrix();
		glTranslatef(ribbons[i].getOffset().x, ribbons[i].getOffset().y, ribbons[i].getOffset().z);
        ribbons[i].draw();
		glPopMatrix();
    }
}

void RibbonManager::exit() {
}

//////////////////////////////////////////////////////////////////////////////////
// oF event handlers
//////////////////////////////////////////////////////////////////////////////////

void RibbonManager::keyPressed (int key) {}

void RibbonManager::mouseDragged(int x, int y, int button) {}

void RibbonManager::mousePressed(int x, int y, int button) {}

void RibbonManager::mouseReleased(int x, int y, int button) {}

void RibbonManager::windowResized(int w, int h) {}

//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////

void RibbonManager::onSlideShowEvent(SlideShowEvent& e){
    //ofLogVerbose("RibbonManager::onSlideShowEvent " + e.toString());
    switch (e.type) {
            
        case SlideShowEvent::SLIDE_SHOW_CLOSE:
            for (int i=0; i<ribbons.size(); i++) {
                ribbons[i].mode = Ribbon::MODE_COREOGRAPHED_NOISE;
                //ribbons[i].mode = Ribbon::MODE_NOISE;
                ribbons[i].tweenOffset(ofVec3f( ofMap(i,0,ribbons.size()-1,-60,60), ofMap(i,0,ribbons.size()-1,-100,100), 0), 6 );
            }
            ribbons[e.slideShowIndex].limitLength = true;
            break;
            
            
        case SlideShowEvent::SLIDE_SHOW_OPEN: {
            for (int i=0; i<ribbons.size(); i++) {
                ribbons[i].mode = Ribbon::MODE_STATIC;
            }
            // set the active ribbon to animate through a sequence of points
            Ribbon& r = ribbons[e.slideShowIndex];
            r.animationIndex=-1;
            vector<ofVec3f> points;
            points.push_back(ofVec3f(500,0,500));
            //points.push_back(ofVec3f(0,100,500));
            points.push_back(ofVec3f(-160,0,500));
            r.animationPoints = points;
            r.next();
            
        } break;
            
            
        case SlideShowEvent::SLIDE_SHOW_NEXT: {
            Ribbon& r = ribbons[e.slideShowIndex];
            r.tweenOffset( ofVec3f(r.offsetTo.x - 20, 0, 0) );
            //r.animateTo(ofVec3f(r.getFront().x-10, 0, 500));
        } break;
            
            
        case SlideShowEvent::SLIDE_SHOW_PREVIOUS: {
            Ribbon& r = ribbons[e.slideShowIndex];
            r.tweenOffset( ofVec3f(r.offsetTo.x + 20, 0, 0) );
            //r.animateTo(ofVec3f(r.getFront().x+10, 0, 500));
        } break;

		case SlideShowEvent::SLIDE_SHOW_GO_TO_SLIDE: {
			Ribbon& r = ribbons[e.slideShowIndex];
			int x = (e.slideIndex+1) * 20;
            r.tweenOffset( ofVec3f(-x, 0, 0) );
		} break;
            
            
        default:
            break;
    }
}


void RibbonManager::onRibbonEvent(RibbonEvent& e){
    //ofLogVerbose("RibbonManager::onRibbonEvent " + e.toString());
    switch (e.type) {
        case RibbonEvent::ANIMATION_COMPLETE:
            if (e.animationIndex==0) {
                //ribbons[e.id].amount.set(0, 0, 20);
                ribbons[e.id].next();
                SlideShowEvent slideShowEventOpen(SlideShowEvent::SLIDE_SHOW_OPENED, e.id);
                ofNotifyEvent(SlideShowEvent::events, slideShowEventOpen);
            }
            else if (e.animationIndex==1) {
                //ribbons[e.id].limitLength = false;
                //ribbons[e.id].next();
            }
            
            break;
        default:
            break;
    }
}

