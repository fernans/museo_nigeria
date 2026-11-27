#include "Ribbon.h"

vector<string> Ribbon::modeNames;

Ribbon::Ribbon() {
    if (modeNames.size() == 0) {
        modeNames.push_back("sin");
        modeNames.push_back("noise");
        modeNames.push_back("coreographed noise");
        modeNames.push_back("static");
        modeNames.push_back("animate");
    }
    setDefaults();
}

void Ribbon::setDefaults() {
    maxPoints = 260;
    thickness = 20;
    freq.set(0.1, 0.1, 0.2);
    amount.set(500, 40, 400);
    color.set(1.0, 0.48, 0.18);
    mode = MODE_COREOGRAPHED_NOISE;
    isPaused = false;
    limitLength = true;
    animationIndex = -1;
    id = -1;
    animateTime = 2;
	wiggleFreq = 0.1;
	wiggleAmp = 2;
	groupFreq.set(0.08, 0.09, 0.1);
	groupAmp.set(800, 300, 500);
}

void Ribbon::setup(){
    seed = rnd = ofRandom(0.01, 0.03);
    rnd2 = seed2 = ofRandom(0.01, 0.03);
}


void Ribbon::animateTo(ofVec3f p){
    pFront = p;
    pFrom = pCurrent;
    pTo = p - offset;
    int duration = animateTime * 1000;
    tween.setParameters(1, easeLinear, ofxTween::easeOut, 0, 1, duration, 0);
    mode = MODE_ANIMATE;
}

void Ribbon::next(){
    //ofLogVerbose("Ribbon::next: " + ofToString(animationIndex) + "/" + ofToString(animationPoints.size()));
    int n = animationPoints.size();
    if (n==0) {
        ofLogError("No animation points to animate to in Ribbon::next");
        return;
    }
    if (animationIndex < n-1) {
        animationIndex++;
        animateTo(animationPoints[animationIndex]);
    } else {
        ofLogWarning("No more animation points to animate to in Ribbon::next");
    }
    
}

void Ribbon::update(){
    
    if (isPaused) return;
    
    float tweenAmt = 0.05;
    bool doPush = true;
    
    ofVec3f p;
    // add points
    if (mode == MODE_SIN) {
        // use sin
        seed += rnd;
        p.x = sin(seed * freq.x) * amount.x;
        p.y = sin(seed * freq.y) * amount.y;
        p.z = sin(seed * freq.z) * amount.z;
    }
    else if (mode == MODE_NOISE) {
        // simplex noise
        seed += rnd;
        seed2 += rnd2;
        p.x = ofLerp(pCurrent.x, ofSignedNoise(0, seed*freq.x*.1) * amount.x, tweenAmt);
        p.y = ofLerp(pCurrent.y, ofSignedNoise(0, seed*freq.y*.1) * amount.y, tweenAmt);
        p.z = ofLerp(pCurrent.z, ofSignedNoise(0, seed2*freq.z*.1) * amount.z, tweenAmt);
		// add a nice wiggle
		wiggleSeed += wiggleFreq;
		ofVec3f direction = p - pCurrent;
		direction.normalize();
		ofVec3f perp = direction.getPerpendicular(ofVec3f(0,1,0));
		p += (perp * sin(wiggleSeed) * wiggleAmp);
    }
    else if (mode == MODE_COREOGRAPHED_NOISE) {
        // simplex noise
        seed = ofGetElapsedTimef();
		p.x = ofLerp(pCurrent.x, ofSignedNoise(0, seed * groupFreq.x) * groupAmp.x, tweenAmt);
        p.y = ofLerp(pCurrent.y, ofSignedNoise(0, seed * groupFreq.y) * groupAmp.y, tweenAmt);
        p.z = ofLerp(pCurrent.z, ofSignedNoise(0, seed * groupFreq.z) * groupAmp.z, tweenAmt);
		// add a nice wiggle
		wiggleSeed += wiggleFreq;
		ofVec3f direction = p - pCurrent;
		direction.normalize();
		ofVec3f perp = direction.getPerpendicular(ofVec3f(0,1,0));
		p += (perp * sin(wiggleSeed) * wiggleAmp);
		color.a = ofLerp(color.a, 255, 0.5);
    }
    else if (mode == MODE_STATIC) {
        // use sin
        seed += rnd;
        //p.x = ofLerp(pCurrent.x, 700, tweenAmt);
        p.x = ofLerp(pCurrent.x, 800, 0.01);
        p.y = ofLerp(pCurrent.y, 0, 0.01);
        p.z = ofLerp(pCurrent.z, 0, 0.01);
		color.a = ofLerp(color.a, 0, 0.1);
    }
    else if (mode == MODE_ANIMATE) {
        doPush = false;
        if (tween.isRunning()) {
            float val = tween.update();
            seed += rnd;
            //ofLogVerbose("Ribbon::update animation tween: " + ofToString(val));easeQuad, ofxTween::easeInOut
            p.x = ofxTween::map(val, 0, 1, pFrom.x, pTo.x, false, easeQuad, ofxTween::easeInOut) + (ofSignedNoise(0, seed * 0.4) * 0);
            p.y = ofxTween::map(val, 0, 1, pFrom.y, pTo.y, false, easeQuad, ofxTween::easeInOut) + (ofSignedNoise(0, seed * 0.1) * 0);
            p.z = ofxTween::map(val, 0, 1, pFrom.z, pTo.z, false, easeQuad, ofxTween::easeInOut) + (ofSignedNoise(0, seed * 1.0) * 40);
            if (tween.isCompleted()) {
                //ofLogVerbose("Ribbon tween complete");
                RibbonEvent ribbonEvent(id, RibbonEvent::ANIMATION_COMPLETE, animationIndex);
                ofNotifyEvent(RibbonEvent::events, ribbonEvent);
            } else  doPush = true;
        }
		color.a = ofLerp(color.a, 255, 0.5);
    }
    
    if (doPush) {
        pCurrent = p;
        points.push_back(p);
    }
    
    // enforce max points/length
    if (limitLength) {
        // remove the last 2 points
        if (points.size() > (int)maxPoints) points.erase(points.begin());
        if (points.size() > (int)maxPoints) points.erase(points.begin());
    }
    
    
    // offset/offsetTween tween
    if (offsetTween.isRunning()) {
        float offsetVal = offsetTween.update();
        offset.x = ofxTween::map(offsetVal, 0, 1, offsetFrom.x, offsetTo.x, true, easeQuad, ofxTween::easeInOut);
        if (tween.isCompleted()) {
        }
    }
    
}

void Ribbon::draw(){
	//ofSetColor(color.r*255, color.g*255, color.b*255, 160);
	ofSetColor(color);
    ofMesh mesh;
	mesh.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);
	for(int i = 1; i < points.size(); i++){
		ofVec3f thisPoint = points[i-1];
		ofVec3f nextPoint = points[i];
		ofVec3f direction = (nextPoint - thisPoint);
		float distance = direction.length();
		ofVec3f unitDirection = direction.normalized();
        
		// set left/right direction based on ribbon direction
		//ofVec3f toTheLeft = unitDirection.getRotated(-90, ofVec3f(0,0,1));
		//ofVec3f toTheRight = unitDirection.getRotated(90, ofVec3f(0,0,1));
        // or fix it so the ribbon is always facing the cam
		ofVec3f toTheLeft = ofVec3f(0,-1,0);
		ofVec3f toTheRight = ofVec3f(0,1,0);
		ofVec3f leftPoint = thisPoint+toTheLeft*thickness;
		ofVec3f rightPoint = thisPoint+toTheRight*thickness;
        
        // calculate normals
        bool hasNormals = false;
        ofVec3f normalLeft, normalRight;
        if (i>0) {
            hasNormals = true;
            normalLeft = leftPoint;// - ofVec3f(0,0,1);
            normalRight = rightPoint;// - ofVec3f(0,0,1);
        }
        
        // add vertices and normals
		mesh.addVertex(ofVec3f(leftPoint.x, leftPoint.y, leftPoint.z));
        if (hasNormals) mesh.addNormal(normalLeft.normalize());
		mesh.addVertex(ofVec3f(rightPoint.x, rightPoint.y, rightPoint.z));
        if (hasNormals) mesh.addNormal(normalRight.normalize());
        
	}

    if(ofGetKeyPressed('w')) mesh.drawWireframe();
    else mesh.draw();
    
    if(ofGetKeyPressed('n')){
        ofDisableLighting();
        vector<ofVec3f> n = mesh.getNormals();
        vector<ofVec3f> v = mesh.getVertices();
        float normalLength = 50.;
        ofSetColor(255);         
        for(int i=0; i < n.size() ;i++){
            ofLine(v[i].x,v[i].y,v[i].z,
                   v[i].x+n[i].x*normalLength,v[i].y+n[i].y*normalLength,v[i].z+n[i].z*normalLength);
            
            ofLine(.98*v[i].x,.98*v[i].y,.98*v[i].z,
                   .98*v[i].x+n[i].x*normalLength*.2,.98*v[i].y+n[i].y*normalLength*.2,.98*v[i].z+n[i].z*normalLength*.2);
            ofLine(.98*v[i].x+n[i].x*normalLength*.2,.98*v[i].y+n[i].y*normalLength*.2,.98*v[i].z+n[i].z*normalLength*.2,
                   v[i].x+n[i].x*normalLength*.2,v[i].y+n[i].y*normalLength*.2,v[i].z+n[i].z*normalLength*.2);
        }
    }
    
    ofSetColor(255);
}


void Ribbon::setMode(Mode mode){this->mode = mode;}
Ribbon::Mode Ribbon::getMode(){return mode;}


void Ribbon::setOffset(ofVec3f p){
    offset = p;
}
ofVec3f Ribbon::getOffset(){
    return offset;
}

ofVec3f Ribbon::getFront(){
    return pFront;
}

void Ribbon::tweenOffset(ofVec3f p, float time){
    offsetFrom = offset;
    offsetTo = p;
    int duration = time * 1000;
    offsetTween.setParameters(1, easeLinear, ofxTween::easeOut, 0, 1, duration, 0);
    offsetTween.start();
}

