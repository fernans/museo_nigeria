
#include "SimpleTimer.h"

SimpleTimer::SimpleTimer(){
    isSimpleTimerReached = false;
    isLooping = false;
    isActive = false;
    name = "timer";
    enableAppEvents();
}
    
float SimpleTimer::getTimeRemaining() {
    if (isActive) {
        float timer = ofGetElapsedTimeMillis() - startTime;
        return (endTime - timer)/1000;
    } else {
        return 0.;
    }
}
    
float SimpleTimer::getTimeElapsed() {
    if (isActive) {
        float timer = ofGetElapsedTimeMillis() - startTime;
        return timer / 1000;
    } else {
        return 0.;
    }
}
    
void SimpleTimer::setup(){}
    
void SimpleTimer::update() {
    if (!isActive) return;
    float timer = ofGetElapsedTimeMillis() - startTime;
	//ofLogVerbose() << name << " timer: " << timer;
    if(timer >= endTime && !isSimpleTimerReached) {
        isSimpleTimerReached = true;
        if (isLooping) start(endTime/1000, true);
        else stop();
        // dispatch event
        SimpleTimerEvent eventArgs(TIMER_COMPLETED);
        ofNotifyEvent(timerCompleteEvent, eventArgs);
    }
}
    
    
// duration in seconds
void SimpleTimer::start(float duration, bool loop) {
    startTime = ofGetElapsedTimeMillis();
    endTime = duration*1000;
    isLooping = loop;
    isSimpleTimerReached = false;
    isActive = true;
}
    
void SimpleTimer::stop() {
    isSimpleTimerReached = false;
    isLooping = false;
    isActive = false;
}