#ifndef INTRO_ANIMATION_H 
#define INTRO_ANIMATION_H 

#include <GL/freeglut.h>
#include <Windows.h>
#include <mmsystem.h>
#include <cmath>
#include<iostream>
#include <soil.h>

class AnimateWindow
{
public:
	//Animation Transition Speed
	static const int AnimationUpdateSpeed = 30; //10ms
	// angle of rotation for the camera direction
	static float angle  ;
	// actual vector representing the camera's direction
	static float lx, lz ;
	// XZ position of the camera
	static float x, z   ;
	//number of seconds animation will be running
	static const int MaxTime = 3000;
	static int duration;
	//the animation window ID
	static int window;
	
public:	
	static void PlayBackgroundSound();
	static void DestroyTheWindow();
	static void switchScreen();
	static void drawCube(float size);
	static void display();
	static void reshape(int width, int height);
	static void update(int value);
	static void AnimateNow(int argc, char **argv, int WIDTH, int HEIGHT, int windowX, int windowY);
};


#endif 
