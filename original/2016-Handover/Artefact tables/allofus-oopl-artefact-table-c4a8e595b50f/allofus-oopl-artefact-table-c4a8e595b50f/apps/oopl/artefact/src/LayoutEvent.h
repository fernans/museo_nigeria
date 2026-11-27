//
//  LayoutEvent.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 20/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"

class LayoutEvent : public ofEventArgs {
    
public:
    enum Type {
        FONT_CHANGED,
        SPACING_CHANGED,
        ARROWS_SHOW_LEFT,
        ARROWS_HIDE_LEFT,
        ARROWS_SHOW_RIGHT,
        ARROWS_HIDE_RIGHT,
		CONTENTS_BUTTON_SHOW,
		CONTENTS_BUTTON_HIDE
    };
    
    string message;
    Type type;
    
    LayoutEvent(Type type) {
        this->type = type;
    }
    
    // 
    // for app wide events, use the static events property below e.g.
    //
    //      ofAddListener(UserEvent::events, this, &AppRenderer::onUserEvent);
    //
    // otherwise, create a new event and args scoped to your class
    //
    static ofEvent <LayoutEvent> events;
};