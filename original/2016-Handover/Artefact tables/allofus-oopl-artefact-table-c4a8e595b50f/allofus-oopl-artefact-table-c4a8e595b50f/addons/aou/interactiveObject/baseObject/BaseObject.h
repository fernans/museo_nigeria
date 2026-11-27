#pragma once

#include "ofMain.h"

class BaseObject {
public:
	string name;
    bool isSetup;
	BaseObject();
	virtual string toString();
protected:
	
};