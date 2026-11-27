#include "GUIManager.h"

GUIManager::GUIManager(){
    currentPageNum = 0;
    isVisible = false;
    enableKeyEvents();
}

void GUIManager::setup() {
    name = "GUIManager";
    setupGUI();
    int n = pages.size();
    for (int i=0; i<n; i++) {
        ofxUILabel* title = (ofxUILabel*)pages[i]->getWidget("page");
        string label = ofToString(i+1) +  "/" + ofToString(n);
        title->setLabel(label);
    }
    isCursorVisible = true;
    //ofHideCursor();
}

void GUIManager::setupGUI() {
    title = "GUI";
    path = "GUI/gui.xml";
    // setup gui page with common stuff
    gui = new ofxUIScrollableCanvas(0,0,UI_W,ofGetHeight()*2);
    ((ofxUIScrollableCanvas*)gui)->setScrollAreaToScreenHeight();
    gui->setDrawBack(true);
    gui->setColorBack(bgColour);
    gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
    gui->addWidgetDown(new ofxUILabel("page", "99/99", OFX_UI_FONT_SMALL));
    gui->addWidgetRight(new ofxUILabel("title", ofToUpper(title), OFX_UI_FONT_LARGE));
    gui->addWidgetDown(new ofxUIFPS(OFX_UI_FONT_SMALL));
    gui->addWidgetDown(new ofxUIButton(UI_SAVE_LABEL, false, UI_BUTTON_H, UI_BUTTON_H));
    gui->addSpacer(UI_SLIDER_W, 2);
    
    /*
    gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
    gui->addSpacer(1, UI_BUTTON_H);
    gui->addButton("<", false, UI_BUTTON_H, UI_BUTTON_H);
    gui->addButton(">", false, UI_BUTTON_H, UI_BUTTON_H);
    gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
     */
    
    // add stuff
    gui->addWidgetDown(new ofxUILabel("background", OFX_UI_FONT_MEDIUM));
    gui->addSlider("bg r", 0, 255, 0., UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(1);
    gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_RIGHT);
    gui->addSlider("bg g", 0, 255, 0., UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(1);
    gui->addSlider("bg b", 0, 255, 0., UI_SLIDER_SMALL_W, UI_SLIDER_H)->setIncrement(1);
    gui->setWidgetPosition(OFX_UI_WIDGET_POSITION_DOWN);
    gui->addSlider("bg a", 0, 255, 0., UI_SLIDER_W, UI_SLIDER_H)->setIncrement(1);
    gui->addSlider("padding", 0, 30, 0., UI_SLIDER_W, UI_SLIDER_H)->setIncrement(1);
    
    gui->addSpacer(0, 40);
    gui->autoSizeToFitWidgets();
    
    // add listener for gui events
    ofAddListener(gui->newGUIEvent, this, &GUIManager::guiEvent);
    // add gui page to gui manager
    addPage(gui);
    // load in our existing saved settings
    gui->loadSettings(path);
    
}

void GUIManager::update() {}

void GUIManager::draw() {}

void GUIManager::exit() {
    ofLogNotice("deleting gui for " + title);
    delete gui;
}

void GUIManager::updateAllPages() {
    int n = pages.size();
    for (int i=0; i<n; i++) {
        pages[i]->setColorBack(bgColour);
        pages[i]->setWidgetSpacing(padding);
        pages[i]->update();
    }
}

void GUIManager::guiEvent(ofxUIEventArgs &e){
    //ofLogNotice("GUIConfigurable guiEvent : " + e.widget->getName());
    if(e.widget->getName() == UI_SAVE_LABEL){
        gui->saveSettings(path);
    }
    
    else if(e.widget->getName() == "bg r"){
        ofxUISlider *slider = (ofxUISlider *) e.widget;
        bgColour.r = slider->getScaledValue();
        updateAllPages();
    } else if(e.widget->getName() == "bg g"){
        ofxUISlider *slider = (ofxUISlider *) e.widget;
        bgColour.g = slider->getScaledValue();
        updateAllPages();
    } else if(e.widget->getName() == "bg b"){
        ofxUISlider *slider = (ofxUISlider *) e.widget;
        bgColour.b = slider->getScaledValue();
        updateAllPages();
    } else if(e.widget->getName() == "bg a"){
        ofxUISlider *slider = (ofxUISlider *) e.widget;
        bgColour.a = slider->getScaledValue();
        updateAllPages();
    } else if(e.widget->getName() == "padding"){
        ofxUISlider *slider = (ofxUISlider *) e.widget;
        padding = slider->getScaledValue();
        updateAllPages();
    }
    else if(e.widget->getName() == "<"){
        showPreviousPage();
    }
    else if(e.widget->getName() == ">"){
        showNextPage();
    }
}


ofxUICanvas* GUIManager::addPage(ofxUICanvas* ui){
    pages.push_back(ui);
	return ui;
}

void GUIManager::showNextPage(){
    if (!pages.size() > 0) return;
    if (++currentPageNum > pages.size()-1) currentPageNum = 0;
    showPage(currentPageNum);
}

void GUIManager::showPreviousPage(){
    if (!pages.size() > 0) return;
    if (--currentPageNum < 0) currentPageNum = pages.size()-1;
    showPage(currentPageNum);
}

void GUIManager::showPage(int num){
    if (!pages.size() > 0) return;
    if (!isVisible) return;
    //ofLogNotice("GUIManager::showPage " + ofToString(num));
    hideAllPages();
    pages[num]->setVisible(true);
}

void GUIManager::showAllPages(){
    for (int i=0; i<pages.size(); i++) {
        pages[i]->setVisible(true);
    }
}

void GUIManager::hideAllPages(){
    for (int i=0; i<pages.size(); i++) {
        pages[i]->setVisible(false);
    }
}

void GUIManager::show(){
    if (!pages.size() > 0) return;
    isVisible = true;
    showPage(currentPageNum);
}

void GUIManager::hide(){
    if (!pages.size() > 0) return;
    isVisible = false;
    hideAllPages();
}


void GUIManager::keyPressed (int key) {
    switch (key) {
        case '[':
        case '-':
            showPreviousPage();
            break;
        case ']':
        case '+':
            showNextPage();
            break;
        case ' ':
            if (isVisible) hide();
            else show();
            break;
        case 'c':
            if (isCursorVisible) ofHideCursor();
            else ofShowCursor();
            isCursorVisible = !isCursorVisible;
            break;
        default:
            break;
    }
}

void GUIManager::mouseDragged(int x, int y, int button){}

void GUIManager::mousePressed(int x, int y, int button){}

void GUIManager::mouseReleased(int x, int y, int button){}

void GUIManager::windowResized(int w, int h){}