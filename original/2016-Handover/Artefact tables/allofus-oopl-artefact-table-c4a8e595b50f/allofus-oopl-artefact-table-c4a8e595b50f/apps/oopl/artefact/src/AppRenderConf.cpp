
#include "AppRenderConf.h"
#include "App.h"

void AppConf::setup(ofBaseApp* app, ofxUIPageManager* guiManager){
    // base setup will create gui and common controls
    GUIConfigurable::setup(guiManager, "App Render", "GUI/app.xml");

	gui->addLabel("Keyboard commands");
    gui->addLabel("o: open slide show", OFX_UI_FONT_SMALL);
    gui->addLabel("c: close slide show", OFX_UI_FONT_SMALL);
    gui->addLabel("f: toggles fullscreen", OFX_UI_FONT_SMALL);
	gui->addSpacer(0, 10);

	gui->addLabel("Idle Timeout");
	gui->addIntSlider("timeout", 3, 180, &((App*)app)->idleTimeout)->setIncrement(1);
	gui->addIntSlider("remaining", 3, 180, &((App*)app)->idleRemaining);
	ofAddListener(gui->newGUIEvent, this, &AppConf::guiEvent);
	gui->addSpacer(0, 10);

	gui->addLabel("Logging");
	vector<string> logLevels;
	logLevels.push_back("OF_LOG_VERBOSE");
	logLevels.push_back("OF_LOG_NOTICE");
	logLevels.push_back("OF_LOG_ERROR");
	ofxUIDropDownList *logDD = gui->addDropDownList("LOG LEVEL", logLevels);
	logDD->setAllowMultiple(false);
	logDD->setAutoClose(true);
	gui->addSpacer(0, 50);
}
	
void AppConf::guiEvent(ofxUIEventArgs &e){
	string name = e.widget->getName();
	// Log level
	if (name == "OF_LOG_VERBOSE") {
		ofSetLogLevel(OF_LOG_VERBOSE);
	}
	else if(name == "OF_LOG_NOTICE"){
		ofSetLogLevel(OF_LOG_NOTICE);
	}
	else if(name == "OF_LOG_ERROR"){
		ofSetLogLevel(OF_LOG_ERROR);
	}
}