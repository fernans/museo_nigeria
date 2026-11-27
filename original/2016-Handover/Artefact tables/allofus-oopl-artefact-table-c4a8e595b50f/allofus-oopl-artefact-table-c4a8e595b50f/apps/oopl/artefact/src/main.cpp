#include "ofMain.h"
#include "App.h"
#include "ofAppGlutWindow.h"
#include "ofxArgs.h"
#include "textTest.h"

int main( int argc, char *argv[] ) {
    
    // get arguments
	ofxArgs* args = ofxArgs::Instance();
	args->init(argc, argv);
	bool fullScreen = args->getBool("-fullScreen", false);
    int logLevel    = args->getInt("-logLevel", 1); // OF_LOG_VERBOSE,OF_LOG_NOTICE,OF_LOG_WARNING,OF_LOG_ERROR,OF_LOG_FATAL_ERROR,OF_LOG_SILENT
    bool logToFile  = args->getBool("-logToFile", true);
    int width = args->getInt("-width", 1440);
    int height = args->getInt("-height", 900);
    
    // setup window
	ofAppGlutWindow window;
    //if (antiAlias) window.setGlutDisplayString("rgb alpha double samples depth"); //rgb double depth alpha samples>=4
    if (fullScreen) ofSetupOpenGL(&window, width, height, OF_FULLSCREEN);
    else ofSetupOpenGL(&window, width, height, OF_WINDOW);
    
    // log level
    ofSetLogLevel((ofLogLevel)logLevel);
    if (logToFile) {
        string format = "log-%Y-%m";
        string timestamp = ofGetTimestampString(format);
        string filename = "logs/" + timestamp + ".txt";
        ofLogToFile(filename, false);
    }
    
	ofRunApp( new App());
}
