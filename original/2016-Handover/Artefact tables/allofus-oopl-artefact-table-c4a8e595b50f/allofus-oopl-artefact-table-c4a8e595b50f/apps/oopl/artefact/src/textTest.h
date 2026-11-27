//
//  textTest.h
//  artefact
//
//  Created by XXX-XXX-XXX (private author) on 03/01/2013.
//  Copyright (c) 2013 Fernans. All rights reserved.
//

#pragma once
#include "ofMain.h"
#include "ofxFTGLFont.h"
#include "TextBlock.h"



class textTest: public ofBaseApp  {
public:
    
    TextBlock block;
    TextBlockParams params;
    
    textTest(){}
    
	void setup(){
        //font.loadFont("fonts/Arial.ttf");
        //params.font = &font;
        block.setup(&params, "Testing dsfg,m zsdgkjnsdgkjnsd kjdsfnb kjsdnfgv lkasndfgjklsdnfgkjnsfkg nskgj a kjashgnk asdhgfkj ahsdkj hasdkjfha skdjfhkjashdfkjashdfkjhsdkjfh skdjfh askjdfh kajsdfhkjasdh f");
        block.alpha = 1;
        block.setPos(30, 30);
    }
	void update(){
        block.update();
    }
	void draw(){
        ofSetColor(0, 0, 0);
        block.draw();
    }
	void exit(){}
	
	void keyPressed(int key){}
	void mouseDragged(int x, int y, int button){}
	void mousePressed(int x, int y, int button){}
	void mouseReleased(int x, int y, int button){}
	void windowResized(int w, int h){}
    
private:
    
};