#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){
	gameStateMngr.setup(&inputDispatcher);
	//ofSetWindowShape(1000, 1000);
	//ofSetWindowPosition(10, 10);
}

//--------------------------------------------------------------
void ofApp::update(){

	gameStateMngr.update();
	
	bool checkCollision = false;
	bool isPlayerColliding = false;
	
	

}

//--------------------------------------------------------------
void ofApp::draw(){	

	gameStateMngr.draw();
	
	
}

void ofApp::makeScreenFlash()
{

}
//--------------------------------------------------------------
void ofApp::keyPressed(int key){
	inputDispatcher.dispatchEvents(
		inputDispatcher.inputEventResolver(EnumEvents::PRESS_KEY,key));
	//gameStateMngr.keyPressed(key);
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){
	inputDispatcher.dispatchEvents(
		inputDispatcher.inputEventResolver(
			EnumEvents::MOVE_MOUSE,
			x, y)
	);
	//gameStateMngr.mouseMoved(x, y);

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

	
	inputDispatcher.dispatchEvents(
		inputDispatcher.inputEventResolver(
			EnumEvents::PRESS_MOUSE,
			x,y,button)
	);
	//gameStateMngr.mousePressed(x, y, button);
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
