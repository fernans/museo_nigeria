//
//  SimpleTimer.h
//
//  Created by XXX-XXX-XXX  // private email
//  Copyright (c) 2012 AllofUs. All rights reserved.
//

#pragma once

#include "ofMain.h"
#include "InteractiveObject.h"
#include "SimpleTimerEvent.h"

class SimpleTimer : public InteractiveObject {
public:
    
    float startTime;
    float endTime;
    bool isSimpleTimerReached;
    bool isLooping;
    bool isActive;
    ofEvent<SimpleTimerEvent> timerCompleteEvent;
	
    
    SimpleTimer();
    float getTimeRemaining();
    float getTimeElapsed();
	void setup();
	void update();
    
    
    // duration in seconds
    void start(float duration, bool loop=false);
    void stop();
	
};