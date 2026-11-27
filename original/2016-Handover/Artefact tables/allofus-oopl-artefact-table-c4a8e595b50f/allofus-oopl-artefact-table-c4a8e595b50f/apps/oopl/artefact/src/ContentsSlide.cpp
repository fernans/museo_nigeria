//
//  ContentsSlide.cpp
//  artefact
//

#include "ContentsSlide.h"
#include "SlideShowEvent.h"

ContentsSlide::ContentsSlide(){	
    state = STATE_CLOSED;
	Slide::Slide();
}

void ContentsSlide::setup(SlideShowModel* model, SlideParams* params){
    
    ofLogVerbose("ContentsSlide::setup, model->title: " + model->title);
    
	this->slideShowModel = model;
    this->params = params;
    this->titleParams = params->titleParams;
	this->subtitleParams = params->subtitleParams;
	this->bodyParams = params->bodyInvBlockParams;

	// Quick shader to provide alpha masking for rounded image corners
	string shaderProgram = "#version 120\n \
	#extension GL_ARB_texture_rectangle : enable\n \
	\
	uniform sampler2DRect tex0;\
	uniform sampler2DRect maskTex;\
	\
	void main (void){\
	vec2 pos = gl_TexCoord[0].st;\
	\
	vec4 src = texture2DRect(tex0, pos);\
	float mask = texture2DRect(maskTex, pos).r;\
	if (src.a < mask ) mask = src.a;\
	\
	gl_FragColor = vec4( src.rgb , mask);\
	}";
	shader.setupShaderFromSource(GL_FRAGMENT_SHADER, shaderProgram);
	shader.linkProgram();
	mask = model->mask;
    
    // timings
    tweenValue = 0;
    openingDuration = 3;
    
    // setup text blocks
    title.setup(titleParams, model->title);
	body.setup(bodyParams, model->body);
    
    // setup media
	string imgTitle;
	for (int i = 0; i < model->chapterModels.size(); i++) {
		images[i].setup(&model->chapterModels[i].image);
		images[i].id = model->chapterModels[i].firstSlideIndex;
		ofAddListener(images[i].uiElementEvent, this, &ContentsSlide::onChapterButtonPress);
		// AG Book Stencil font doesn't support the '>' character so we insert it as an image instead
		// to make sure there's room in the text block, we add some '>' characters to make white space
		imgTitle = model->chapterModels[i].title + ">>>>>>";
		ofLogVerbose() << "image title: " << imgTitle;
		imageTitles[i].setup(subtitleParams, imgTitle);
		imageTitles[i].showProgress = images[i].showProgress = 0;
	}
    
    // set layout
    updateLayout();
	state = STATE_CLOSED;
    
}

void ContentsSlide::refreshParams(SlideParams* params){
    this->params = params;
	this->titleParams = params->titleParams;
    this->bodyParams = params->bodyInvBlockParams;
	this->subtitleParams = params->subtitleParams;
	this->captionParams = params->captionParams;
	
    title.refreshParams(titleParams);
    body.refreshParams(bodyParams);
	caption.refreshParams(captionParams);
	for (int i = 0; i < slideShowModel->chapterModels.size(); i++) {
		imageTitles[i].refreshParams(subtitleParams);
	}

    // set layout
    updateLayout();
}

void ContentsSlide::update(){
	Slide::update();
	float amt = 0.8;
	if (tween.isRunning()) {
		if (state==STATE_OPENING) {
			for (int i = 0; i < slideShowModel->chapterModels.size(); i++) {
				imageTitles[i].showProgress = 
				images[i].showProgress = ofLerp(images[i].showProgress,
					ofxTween::map(tweenValue, .4, 1, 0, 1, true, easeQuad, ofxTween::easeInOut), amt);
			}
		}
		else if (state==STATE_CLOSING) {
			for (int i = 0; i < slideShowModel->chapterModels.size(); i++) {
				imageTitles[i].showProgress = 
				images[i].showProgress = ofLerp(images[i].showProgress,
					ofxTween::map(tweenValue, 0, 0.6, 1, 0, true, easeQuad, ofxTween::easeInOut), amt);
			}
		}
	}

	fbo.begin();
	ofClear(255,255,255,0);
	for (int i = 0; i < slideShowModel->chapterModels.size(); i++) {
		images[i].draw();
	}
	fbo.end();
}

void ContentsSlide::draw(){
    if (state==STATE_CLOSED) return;

	ofSetColor(255, images[0].showProgress * 255);
	slideShowModel->gradientBg->draw(0,0);
	int imgCount = slideShowModel->chapterModels.size();
	int offset = 10;
	for (int i = 0; i < imgCount; i++) {
		if (images[i].getIsShown())
			slideShowModel->contentsImageBg->draw(images[i].x - offset, images[i].y - offset);
	}

	// the mask texture and images texture are both updated in updateLayout()
	// this shader usses the former to mask the latter
	shader.begin();
	glActiveTexture(GL_TEXTURE0);
    fbo.getTextureReference().bind();
	glActiveTexture(GL_TEXTURE1);
    maskFbo.getTextureReference().bind();
    shader.setUniform1i("tex0", 0);
    shader.setUniform1i("maskTex", 1);
	float w = fbo.getWidth();
    float h = fbo.getHeight();
    glBegin(GL_QUADS);
    glMultiTexCoord2f(GL_TEXTURE0, 0.0f, h); glVertex3f(0, h, 0);
    glMultiTexCoord2f(GL_TEXTURE0, 0.0f, 0.0f); glVertex3f(0, 0, 0);
    glMultiTexCoord2f(GL_TEXTURE0, w, 0.0f); glVertex3f(w, 0, 0);
    glMultiTexCoord2f(GL_TEXTURE0, w, h); glVertex3f(w, h, 0);
    glEnd();
	maskFbo.getTextureReference().unbind();
	glActiveTexture(GL_TEXTURE0);
	fbo.getTextureReference().unbind();
    shader.end();
	
	// AG Book Stencil font doesn't support the '>' character so we insert it as an image instead
	// The offset is based on the image size and padding
	ofPoint arrowOffset = ofPoint(-25, -25);
	for (int i = 0; i < slideShowModel->chapterModels.size(); i++) {
		imageTitles[i].draw();
		slideShowModel->arrow->draw(imageTitles[i].position + imageTitles[i].textBoundsRect.getBottomRight() + arrowOffset);
	}
    if (slideShowModel->body!="") body.draw();
    // debug draw
    if (params->debug){
        ofSetColor(255, 0, 0);
        ofRect(pos.x-100, pos.y, 200*tweenValue, 20);
        ofSetColor(255);
    }
}

void ContentsSlide::open(ofVec3f p){
	Slide::open();
	for (int i = 0; i < slideShowModel->chapterModels.size(); i++) {
		images[i].show();
	}
	updateLayout();
}
void ContentsSlide::close(ofVec3f p){
	Slide::close();
	for (int i = 0; i < slideShowModel->chapterModels.size(); i++) {
		images[i].hide();
	}
}

//////////////////////////////////////////////////////////////////////////////////
// private
//////////////////////////////////////////////////////////////////////////////////

void ContentsSlide::updateLayout(){
    //ofLogVerbose("ContentsSlide::updateLayout");
	int copySpace = 84;
    title.setPos(copySpace, copySpace*2);
	body.setPos(copySpace, title.y + title.height);

	int imgW = 300;
	int imgH = 377;
	int imgSpace = 128;
	int imgCount = slideShowModel->chapterModels.size();
	int totalImgW = ((imgW + imgSpace) * imgCount) - imgSpace;
	int x = (ofGetWidth()*.5) - (totalImgW*.5);
	int y = ofGetHeight() - 186 - imgH;

	fbo.allocate(ofGetWidth(), ofGetHeight());
	maskFbo.allocate(ofGetWidth(), ofGetHeight());
    fbo.begin();
    ofClear(0,0,0,0);
    fbo.end();

	maskFbo.begin();
	ofClear(0,0,0,0);
	for (int i = 0; i < imgCount; i++) {
		images[i].setPos(x, y);
		mask->draw(x, y);
		images[i].setHeight(370);
		images[i].setWidth(300);
		imageTitles[i].setPos(x - 5, ofGetHeight() - 186 - imageTitles[i].height + 5);
		x += imgW + imgSpace;
	}
    maskFbo.end();
}


void ContentsSlide::onChapterButtonPress(UIElementEvent& e){
    ofLogVerbose("ContentsSlide::onChapterButtonPress " + e.toString());
    if (e.type==UIElementEvent::TYPE_PRESSED) {
		SlideShowEvent slideShowEvent(SlideShowEvent::SLIDE_SHOW_GO_TO_SLIDE, 0, e.id);
        ofNotifyEvent(SlideShowEvent::events, slideShowEvent);
    }
}