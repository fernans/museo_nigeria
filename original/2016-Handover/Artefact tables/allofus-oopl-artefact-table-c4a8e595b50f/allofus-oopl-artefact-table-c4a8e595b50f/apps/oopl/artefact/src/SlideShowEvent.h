//
//  SlideShowEvent.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 21/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"

class SlideShowEvent : public ofEventArgs {
    
public:
    enum Type {
        SLIDE_SHOW_OPEN,
        SLIDE_SHOW_OPENED,
        SLIDE_SHOW_CLOSE,
        SLIDE_SHOW_CLOSED,
        SLIDE_SHOW_NEXT,
        SLIDE_SHOW_PREVIOUS,
        SLIDE_SHOW_GO_TO_SLIDE,
		OVERLAY_OPEN,
		OVERLAY_CLOSE
    };
    
    string message;
    Type type;
    int slideShowIndex;
    int slideIndex;
    
    SlideShowEvent(Type type, int slideShowIndex, int slideIndex=-1) {
        this->type = type;
        this->slideShowIndex = slideShowIndex;
        this->slideIndex = slideIndex;
    }
    
    string toString(){
        string s = "Slide Show Event, type: ";
        if (type == SLIDE_SHOW_OPEN) s+="SLIDE_SHOW_OPEN";
        else if (type == SLIDE_SHOW_OPENED) s+="SLIDE_SHOW_OPENED";
        else if (type == SLIDE_SHOW_CLOSE) s+="SLIDE_SHOW_CLOSE";
        else if (type == SLIDE_SHOW_CLOSED) s+="SLIDE_SHOW_CLOSED";
        else if (type == SLIDE_SHOW_NEXT) s+="SLIDE_SHOW_NEXT";
        else if (type == SLIDE_SHOW_PREVIOUS) s+="SLIDE_SHOW_PREVIOUS";
        else if (type == SLIDE_SHOW_GO_TO_SLIDE) s+="SLIDE_SHOW_GO_TO_SLIDE";
        else if (type == OVERLAY_OPEN) s+="OVERLAY_OPEN";
        else if (type == OVERLAY_CLOSE) s+="OVERLAY_CLOSE";
        else s+="TYPE_NOT_SET";
        s+= " slide show index: " + ofToString(slideShowIndex);
        return s;
    }
    
    // 
    // for app wide events, use the static events property below e.g.
    //
    //      ofAddListener(UserEvent::events, this, &AppRenderer::onUserEvent);
    //
    // otherwise, create a new event and args scoped to your class
    //
    static ofEvent <SlideShowEvent> events;
};