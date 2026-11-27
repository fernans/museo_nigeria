#include "App.h"
#include "SlideShowEvent.h"

void App::setup() {

	// get paramters passed into the exe
	// Each table runs the same software but with different content
	// Content is switched by setting the path to the XML file e.g.
	// "..\..\artefact.exe" -xmlPath="content/media/A Call To Service/a call to service.xml" -width=1920 -height=1080 -logLevel=1 -fullScreen=1 -logToFile=1
	// See bin/data/scripts for all table startup scripts
	ofxArgs* args = ofxArgs::Instance();
	string xmlPath = args->getString("-xmlPath", "content/media/Raising a Leader/raising-a-leader.xml");
	//string xmlPath = args->getString("-xmlPath", "content/media/A Call To Service/a call to service.xml");
	//string xmlPath = args->getString("-xmlPath", "content/media/Democratic President/Democratic president.xml");
	//string xmlPath = args->getString("-xmlPath", "content/media/From Farm to Prison/from farm to prison.xml");
	//string xmlPath = args->getString("-xmlPath", "content/media/Inspiring a Nation/Inspiring a nation.xml");

	// Load and setup the content
	ofLogNotice() << "content path: " << xmlPath;
    contentXml.loadFile(xmlPath);
    content.setup(&contentXml);
	idleTimeout = 60.0;

    //  Setup renderers
    slideShowManager.setup(&content);
    ribbonManager.setup(&content);
    appRenderer.setup(&content, &slideShowManager, &ribbonManager);
    
	// GUI
    // setup gui pages
    guiManager.setup("GUI", 10, 300);

	// Setup each GUI page, passing in a reference to the renderer it operates on
    appConf.setup(this, &guiManager);
    sceneRenderConf.setup(&appRenderer, &guiManager);
    ribbonsConf.setup(&ribbonManager, &guiManager);
	slideConf.setup(&content.slideParams, &slideShowManager, &guiManager);
    fontsConf.setup(&content.assets.fonts, &appRenderer, &guiManager);
    
	// Add all pages to the GUI managers
	guiManager.addPage(appConf.gui);
	guiManager.addPage(sceneRenderConf.gui);
	guiManager.addPage(ribbonsConf.gui);
	guiManager.addPage(slideConf.gui);
	guiManager.addPage(fontsConf.gui);
    guiManager.setupPages();
    guiManager.hide();
	
	// Listen to custom events: GUI and idle timer
	fontsConf.notifyUpdate();
    ofAddListener(timer.timerCompleteEvent, this, &App::onIdleTimeReached);
}

void App::update() {
    appRenderer.update();
	idleRemaining = timer.getTimeRemaining();
	if (slideShowManager.isVideoPlaying()) timer.start(idleTimeout);
}

void App::draw() {
    appRenderer.draw();
}

void App::exit() {
    appRenderer.exit();
	appConf.exit();
	sceneRenderConf.exit();
	ribbonsConf.exit();
	slideConf.exit();
	fontsConf.exit();
}


//////////////////////////////////////////////////////////////////////////////////
// oF event handlers
//////////////////////////////////////////////////////////////////////////////////

void App::keyPressed (int key) {
    switch (key) {
        case 'f':
            ofToggleFullscreen();
            break;
        default:
            break;
    }
}

void App::mousePressed(int x, int y, int button) {
	timer.start(idleTimeout);
}

void App::windowResized(int w, int h) {
    appRenderer.windowResized(w, h);
}


//////////////////////////////////////////////////////////////////////////////////
// Custom event listeners
//////////////////////////////////////////////////////////////////////////////////

void App::onIdleTimeReached(SimpleTimerEvent &e){
	SlideShowEvent args(SlideShowEvent::SLIDE_SHOW_CLOSE, 0);
    ofNotifyEvent(SlideShowEvent::events, args);
}