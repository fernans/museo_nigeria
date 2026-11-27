//
//  RibbonEvent.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 23/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"

class RibbonEvent : public ofEventArgs {
    
public:
    enum Type {
        ANIMATION_COMPLETE,
    };
    
    int id;
    Type type;
    int animationIndex;
    
    RibbonEvent(int id, Type type, int animationIndex=-1) {
        this->id = id;
        this->type = type;
        this->animationIndex = animationIndex;
    }
    
    string toString(){
        string s = "Ribbon Event, type: ";
        if (type == ANIMATION_COMPLETE) s+="ANIMATION_COMPLETE";
        else s+="TYPE_NOT_SET";
        s+= " ribbon id: " + ofToString(id);
        s+= " ribbon animation index: " + ofToString(animationIndex);
        return s;
    }
    
    // 
    // for app wide events, use the static events property below e.g.
    //
    //      ofAddListener(UserEvent::events, this, &AppRenderer::onUserEvent);
    //
    // otherwise, create a new event and args scoped to your class
    //
    static ofEvent <RibbonEvent> events;
};