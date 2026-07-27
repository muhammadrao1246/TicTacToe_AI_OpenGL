
#include "stdafx.h"
#include "IntroAnimation.h"



float AnimateWindow::angle = 0.0;
float AnimateWindow::lx = 0.0f; 
float AnimateWindow::lz = -1.0f;
float AnimateWindow::x = 0.0f;
float AnimateWindow::z = 5.0f;
int AnimateWindow::duration = 0;
int AnimateWindow::window = NULL;

void AnimateWindow::PlayBackgroundSound()
	{
		PlaySoundA("assets\\intro_sound.wav",NULL,SND_ASYNC);
	}
void AnimateWindow::DestroyTheWindow()
	{
		glutPostRedisplay();
		
		//glutLeaveMainLoop();
		//glutDestroyWindow(window);
		
	}
void AnimateWindow::switchScreen()
	{

	}
void AnimateWindow::drawCube(float size)
	{
		// draw front face
		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-size, -size,  size);
		glTexCoord2f(1.0f, 0.0f); glVertex3f( size, -size,  size);
		glTexCoord2f(1.0f, 1.0f); glVertex3f( size,  size,  size);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-size,  size,  size);
		glEnd();

		// draw back face
		glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-size, -size, -size);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-size,  size, -size);
		glTexCoord2f(0.0f, 1.0f); glVertex3f( size,  size, -size);
		glTexCoord2f(0.0f, 0.0f); glVertex3f( size, -size, -size);
		glEnd();

		// draw top face
		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-size,  size, -size);
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-size,  size,  size);
		glTexCoord2f(1.0f, 0.0f); glVertex3f( size,  size,  size);
		glTexCoord2f(1.0f, 1.0f); glVertex3f( size,  size, -size);
		glEnd();

		// draw bottom face
		glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-size, -size, -size);
		glTexCoord2f(0.0f, 1.0f); glVertex3f( size, -size, -size);
		glTexCoord2f(0.0f, 0.0f); glVertex3f( size, -size,  size);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-size, -size,  size);
		glEnd();

		// draw left face
		glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-size, -size, -size);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-size,  size, -size);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-size,  size,  size);
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-size, -size, size);
		glEnd();
		// draw right face
		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex3f( size, -size, -size);
		glTexCoord2f(1.0f, 0.0f); glVertex3f( size, -size,  size);
		glTexCoord2f(1.0f, 1.0f); glVertex3f( size,  size,  size);
		glTexCoord2f(0.0f, 1.0f); glVertex3f( size,  size, -size);
		glEnd();

	}
void AnimateWindow::display()
	{
		// clear the color and depth buffers
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);// reset transformations
		glLoadIdentity();

		// set the camera position and direction
		gluLookAt(x, 1.0f, z, x + lx, 1.0f, z + lz, 0.0f, 1.0f, 0.0f);

		// draw the cube
		glPushMatrix();
		glTranslatef(0.0f, 2.0f, -5.0f);
		glRotatef(angle, 1.0f, 1.0f, 1.0f);
		glScalef(1.2f, 1.3f, 1.3f);
		drawCube(1.0f);
		glPopMatrix();

		// draw TicTacToeAi text
		glPushMatrix();
		glTranslatef(-3.5f, -1.5f, -5.0f);
		glRotatef(0.0f, 1.0f, 1.0f, 1.0f);
		glColor3f(1.0f, 1.0f, 1.0f);
		glScalef(0.01f, 0.01f, 0.01f);
		glutStrokeString(GLUT_STROKE_ROMAN, (const unsigned char*)"TicTacToeAi");
		glPopMatrix();

		// swap buffers to display the image
		glutSwapBuffers();
	}
void AnimateWindow::reshape(int width, int height)
	{
		// set the viewport to be the entire window
		glViewport(0, 0, width, height);// set the perspective
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		gluPerspective(45.0, (float)width / (float)height, 0.1, 100.0);

		// switch to modelview matrix for transformations
		glMatrixMode(GL_MODELVIEW);
	}
void AnimateWindow::update(int value)
	{
		angle += 1.0f;
		if (angle > 360.0f)
			angle -= 360.0f;
		glutTimerFunc(25, update, value);
	}
void AnimateWindow::AnimateNow(int argc, char **argv, int WIDTH, int HEIGHT, int DesktopWidth, int DesktopHeight)
	{
		//calculate center
		//display screen desktop or laptop bounds
		int width = GetSystemMetrics(SM_CXSCREEN);
		int height = GetSystemMetrics(SM_CYSCREEN);

		//to center the opengl window
		int windowX = (width - WIDTH) / 2;
		int windowY = (height - HEIGHT) / 2;

		// initialize GLUT
		glutInit(&argc, argv);
		glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA | GLUT_MULTISAMPLE | GLUT_BORDERLESS | GLUT_CAPTIONLESS);
		glutInitWindowPosition(windowX, windowY);
		glutInitWindowSize(WIDTH, HEIGHT);
		window = glutCreateWindow("Tic Tac Toe Animation");// register callback functions

		glutDisplayFunc(display);
		glutReshapeFunc(reshape);
		glutTimerFunc(AnimationUpdateSpeed, update, AnimationUpdateSpeed);
		PlayBackgroundSound();
		
		// load the texture
		GLuint tex = SOIL_load_OGL_texture("assets\\brick.jpg", SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID, SOIL_FLAG_INVERT_Y);

		// set the texture parameters
		glBindTexture(GL_TEXTURE_2D, tex);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

		// enable texture mapping
		glEnable(GL_TEXTURE_2D);

		// set the clear color to light gray
		glClearColor(0.888f, 0.888f, 0.888f, 0.0f);

		// enable depth testing
		glEnable(GL_DEPTH_TEST);

		// enter the main loop
		glutMainLoop();
	}
	