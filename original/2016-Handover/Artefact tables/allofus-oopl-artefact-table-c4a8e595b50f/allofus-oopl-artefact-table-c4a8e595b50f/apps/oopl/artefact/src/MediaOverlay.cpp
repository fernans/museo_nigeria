#include "MediaOverlay.h"
#include "SlideShowEvent.h"


// Opens a larger image or video over the top of a slide
// the media position and transform is set to match the slide image initially
// It then tweens open

MediaOverlay::MediaOverlay(){
	ImageBlock::ImageBlock();
	isVideo = false;
	border = 100;
	timer.name = "OverlayTimer";
	state = STATE_CLOSED;
	name = "Media Overlay";
}

void MediaOverlay::setup(ofVideoPlayer* video){
	isVideo = true;
	videoPlayer.setup(video);
	enableMouseEvents();
}

void MediaOverlay::setup(ofImage* image) {
	enableMouseEvents();
    this->image = image;
}

void MediaOverlay::show(ofRectangle rect){
	// triggers the opening animation of the media overlay
	// sets up min/max rects which are used to tween the overlays size and position
	// rect is passed in so that we can match the current slide's image size and transform

	// first calculate the open width and height of the media
	float w, h;
	float maxw = ofGetWidth() - border;
	float maxh = ofGetHeight() - border;
	float scale = 1;
	if (isVideo) {
		w = videoPlayer.getWidth();
		h = videoPlayer.getHeight();
	} else {
		w = image->getWidth();
		h = image->getHeight();
	}
	if (w > maxw) {
		scale = maxw/w;
	}
	if(h > maxh){
		float hscale = maxh/h;
		if (hscale < scale) scale = hscale;
	}

	// The use the w/h to calculate the open, centred position
	int x = (ofGetWidth()*.5) - (w*scale*.5);
	int y = (ofGetHeight()*.5) - (h*scale*.5);

	// set the open and closed rects
	maxRect.set(x, y, w*scale, h*scale);
	minRect = rect;

	// The video player starts from the begining each time it's opened
	// restart and play the media
	if (isVideo) {
		videoPlayer.playMedia();
		videoPlayer.resetMedia();
	}

	// Call the super to update the state and start the timer
	UIElement::show();

	// Finally dispatch an event so the app knows we're opening
	SlideShowEvent args(SlideShowEvent::OVERLAY_OPEN, -1);
    ofNotifyEvent(SlideShowEvent::events, args);
}

void MediaOverlay::hide() {
	if (isVideo) {
		videoPlayer.pauseMedia();
	}
	UIElement::hide();
}


void MediaOverlay::update(){
	timer.update();
	if (state == STATE_CLOSING && timer.getTimeRemaining()<=0) {
		state = STATE_CLOSED;
		if (isVideo) {
			videoPlayer.resetMedia();
		}
		SlideShowEvent args(SlideShowEvent::OVERLAY_CLOSE, -1);
		ofNotifyEvent(SlideShowEvent::events, args);
	}
	else if (state == STATE_OPENING && timer.getTimeRemaining()<=0) {
		state = STATE_OPEN;
		if (isVideo) {
			videoPlayer.playMedia();
		}
	}
	if (isVideo){
		videoPlayer.update();
		if (state == STATE_OPEN && videoPlayer.video->getIsMovieDone()) {
			hide();
		}

	}
	UIElement::update();
}


void MediaOverlay::draw(){
	if (state != STATE_CLOSED) {
		// First draw in a fullscreen white opaque background to knock back the rest of the interface
		int maxAlpha = 245;
		ofSetColor(255,255,255,ofxTween::map(showProgress, 0, 1, 0, maxAlpha, true, easeQuad, ofxTween::easeInOut) );
		ofRect(0,0,ofGetWidth(),ofGetHeight());
		// Now draw the image/video
		// The video/image needs to tween from its closed rotated position to its open position
		// The target rect is set based on tweening values between a min and max rect which is set  in show()
		ofRectangle rect;
		rect.x = ofxTween::map(showProgress, 0, 1, minRect.x, maxRect.x, true, easeQuad, ofxTween::easeInOut);
		rect.y = ofxTween::map(showProgress, 0, 1, minRect.y, maxRect.y, true, easeQuad, ofxTween::easeInOut);
		rect.width = ofxTween::map(showProgress, 0, 1, minRect.width, maxRect.width, true, easeQuad, ofxTween::easeInOut);
		rect.height = ofxTween::map(showProgress, 0, 1, minRect.height, maxRect.height, true, easeQuad, ofxTween::easeInOut);
		float rot = ofxTween::map(showProgress, 0, 1, -4, 0, true, easeQuad, ofxTween::easeInOut);
		setPosAndSize(0,0,ofGetWidth(),ofGetHeight());
		ofSetColor(255, 255, 255, 255);
		ofPushMatrix();
		ofRotateZ(rot);
		if (isVideo) {
			videoPlayer.draw(rect.x, rect.y, rect.width, rect.height);
		}
		else {
			image->draw(rect.x, rect.y, rect.width, rect.height);
		}
		ofPopMatrix();
		// Quick debug draw
		//ofSetColor(255, 0, 0);
		//ofDrawBitmapString(ofToString(showProgress) + " " + getStateString(), rect.x, rect.y);
	}
}