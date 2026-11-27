//
//  AppRenderer.cpp
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 13/11/2012.
//  Copyright (c) 2012 Fernans. All rights reserved.
//

#include "AppRenderer.h"

AppRenderer::AppRenderer() {
    slideShowManager = NULL;
    setDefaults();
}

void AppRenderer::setDefaults() {
    fboSamples = 4;
	lightsEnabled = false;
	cameraPos.set(0, 0, 600);
}

void AppRenderer::setup(Content* content, SlideShowManager* slideShowManager, RibbonManager* ribbonManager) {

    // lights
    // shininess is a value between 0 - 128, 128 being the most shiny
	material.setShininess(0);
    // the light highlight of the material
	material.setSpecularColor(ofColor(255, 255, 255, 255));
    // cam
    usecamera = true;
    // content
    this->content = content;
    // renderers
    this->slideShowManager = slideShowManager;
    this->ribbonManager = ribbonManager;
    bg.loadImage("images/bg/bg.jpg");
    ui.setup(content);
	// allocate fbo for multisampled ribbons
	allocateFBO();
	// listen to keyboard events
    enableKeyEvents();
    // custom events
    ofAddListener(SlideShowEvent::events, this, &AppRenderer::onSlideShowEvent);
}

void AppRenderer::allocateFBO(){
	fbo.allocate(ofGetWidth(), ofGetHeight(), GL_RGB, (int)fboSamples);
}

void AppRenderer::update() {
    if (!camera.getMouseInputEnabled()){
        camera.lookAt(ofVec3f(0,0,0));
        camera.setPosition(cameraPos);
    }
    slideShowManager->update();
    ribbonManager->update();
    ui.update();
	// draw 3d scene into FBO for antialiasing
	fbo.begin();
		ofClear(255,255,255, 0);
        drawBG();
		drawScene();
		ui.draw();
		slideShowManager->draw();
	fbo.end();
}

void AppRenderer::draw() {
    ofSetColor(255);
    fbo.draw(0,0);
    ofSetColor(255);
}

void AppRenderer::drawBG(){
    bg.draw(0, 0);
}

void AppRenderer::drawScene(bool drawGrey){
	// start camera, lights, depth
    if (usecamera) camera.begin();
    glEnable(GL_DEPTH_TEST);
    startLights();
    material.begin();
    // 3d stuff
    ribbonManager->draw();
    material.end();
    // end camera, lights, depth
    endLights();
    glDisable(GL_DEPTH_TEST);
    if (usecamera) camera.end();
}

void AppRenderer::startLights(){
    if (lightsEnabled) {
        ofEnableLighting();
        for (int i = 0; i < LIGHT_COUNT; i++) {
            if (lightConfigs[i].isEnabled) {
                lights[i].enable();
                lightConfigs[i].type = LIGHT_TYPE_SPOT;
                // Set light type
                switch (lightConfigs[i].type) {
                    case LIGHT_TYPE_DIR:
                        lights[i].setDirectional();
                        break;
                    case LIGHT_TYPE_SPOT:
                        lights[i].setSpotlight();
                        lights[i].lookAt(lightConfigs[i].target);
                        lights[i].setSpotConcentration(lightConfigs[i].concentration);
                        lights[i].setSpotlightCutOff(lightConfigs[i].cutoff);
                        lights[i].setAttenuation(lightConfigs[i].attenuationConst, 0, 0);
                        break;
                    case LIGHT_TYPE_POINT:
                        lights[i].setPointLight();
                        break;
                    default:
                        lights[i].setDirectional();
                        break;
                }
                // set pos and colours
                lights[i].setPosition(lightConfigs[i].pos);
                lights[i].setAmbientColor(lightConfigs[i].lightColorAmbient);
                lights[i].setDiffuseColor(lightConfigs[i].lightColorDiffuse);
                lights[i].setSpecularColor(lightConfigs[i].lightSpecular);
                if (ofGetKeyPressed('l')) lights[i].customDraw();
            } else {
                // light is disabled
                lights[i].disable();
            }
        }
    } else {
        ofDisableLighting();
    }
}


void AppRenderer::endLights(){
    if (lightsEnabled) {
        ofDisableLighting();
    }
}

void AppRenderer::exit() {
}

//////////////////////////////////////////////////////////////////////////////////
// oF event handlers
//////////////////////////////////////////////////////////////////////////////////

void AppRenderer::keyPressed (int key) {
    switch (key) {

        case 'o':{
            SlideShowEvent slideShowEventOpen(SlideShowEvent::SLIDE_SHOW_OPEN, 0);
            ofNotifyEvent(SlideShowEvent::events, slideShowEventOpen);
				 } break;
        
        case 'c': {
            SlideShowEvent slideShowEventClose(SlideShowEvent::SLIDE_SHOW_CLOSE, 0);
            ofNotifyEvent(SlideShowEvent::events, slideShowEventClose);
				  } break;
            
        case ',': {
            SlideShowEvent slideShowEventPrev(SlideShowEvent::SLIDE_SHOW_PREVIOUS, 0);
            ofNotifyEvent(SlideShowEvent::events, slideShowEventPrev);
				  } break;
            
        case '.': {
            SlideShowEvent slideShowEventNext(SlideShowEvent::SLIDE_SHOW_NEXT, 0);
            ofNotifyEvent(SlideShowEvent::events, slideShowEventNext);
				  } break;
            
        default:
            break;
    }
}

void AppRenderer::mouseDragged(int x, int y, int button) {}

void AppRenderer::mousePressed(int x, int y, int button) {}

void AppRenderer::mouseReleased(int x, int y, int button) {}

void AppRenderer::windowResized(int w, int h) {
	allocateFBO();
}

//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////

void AppRenderer::onSlideShowEvent(SlideShowEvent& e){
    //ofLogVerbose("AppRenderer::onSlideShowEvent " + e.toString());
}

