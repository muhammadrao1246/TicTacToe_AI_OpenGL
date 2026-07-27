#include "stdafx.h"
#include "IntroAnimation.h"
#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <GL/glut.h>

using namespace std;

//current openGL window width height
const int WIDTH = 600;
const int HEIGHT = 600;

//display screen desktop or laptop bounds
int width = GetSystemMetrics(SM_CXSCREEN);
int height = GetSystemMetrics(SM_CYSCREEN);

//to center the opengl window
int windowX = (width - WIDTH) / 2;
int windowY = (height - HEIGHT) / 2;

const int CELL_SIZE = 200;
const int GRID_SIZE = 3;

int possibilities_against_AI = 9; //max possiblities can be formed on a turn

enum class CellState { EMPTY, CROSS, CIRCLE };
enum class GameState { STARTING, PLAYING, PLAYER_WON, AI_WON, DRAW };

char *resultString = ""; //default DRAWN , AI_WON, HUMAN_WON

//duplicate of board array below for resetting the game 
vector<CellState> emptyState(GRID_SIZE* GRID_SIZE, CellState::EMPTY); 

vector<CellState> board(GRID_SIZE* GRID_SIZE, CellState::EMPTY);

GameState gameState;
CellState currentPlayer;

int preventUnneccessaryMouseClicks = 0;

// Set Player
CellState setPlayer(CellState player)
{
	CellState temp =  (player == CellState::CROSS) ? CellState::CIRCLE : CellState::CROSS;
	return temp;
}

// Evaluate the board state for the given player
int evaluate(CellState player) {
    if (player == CellState::CROSS) {
        if (gameState == GameState::PLAYER_WON) {
            return 1;
        }
        else if (gameState == GameState::AI_WON) {
            return -1;
        }
        else {
            return 0;
        }
    }
    else {
        if (gameState == GameState::AI_WON) {
            return 1;
        }
        else if (gameState == GameState::PLAYER_WON) {
            return -1;
        }
        else {
            return 0;
        }
    }
}

// Check if the given player has won
bool hasWon(CellState player) {
    for (int row = 0; row < GRID_SIZE; row++) {
        bool win = true;
        for (int col = 0; col < GRID_SIZE; col++) {
            if (board[row * GRID_SIZE + col] != player) {
                win = false;
                break;
            }
        }
        if (win) {
            return true;
        }
    }
    for (int col = 0; col < GRID_SIZE; col++) {
        bool win = true;
        for (int row = 0; row < GRID_SIZE; row++) {
            if (board[row * GRID_SIZE + col] != player) {
                win = false;
                break;
            }
        }
        if (win) {
            return true;
        }
    }
    bool win = true;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (board[i * GRID_SIZE + i] != player) {
            win = false;
            break;
        }
    }
    if (win) {
        return true;
    }
    win = true;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (board[i * GRID_SIZE + (GRID_SIZE - 1 - i)] != player) {
            win = false;
            break;
        }
    }
    return win;
}

// Check if the board is full
bool isFull() {
    for (int i = 0; i < GRID_SIZE * GRID_SIZE; i++) {
        if (board[i] == CellState::EMPTY) {
            return false;
        }
    }
    return true;
}

// Get the available moves on the board
vector<int> getAvailableMoves() {
    vector<int> moves;
    for (int i = 0; i < GRID_SIZE * GRID_SIZE; i++) {
        if (board[i] == CellState::EMPTY) {
            moves.push_back(i);
        }
    }
    return moves;
}

// Perform a move on the board
void makeMove(int index, CellState player) 
{
    board[index] = player;
    if (hasWon(player)) {
        if (player == CellState::CROSS) {
            gameState = GameState::PLAYER_WON;
			resultString = "PLAYER_WON";
        }
        else {
            gameState = GameState::AI_WON;
			resultString = "AI_WON";
        }
    }
    else if (isFull()) {
        gameState = GameState::DRAW;
		resultString = "DRAWN";
    }
	
}

// Draw the game board
void drawBoard() {
	glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glLineWidth(5);

    // Draw the grid lines
    glBegin(GL_LINES);
    glColor3f(1, 1, 1);
    
	for (int i = 1; i < GRID_SIZE; i++) {
        glVertex2f(i * CELL_SIZE, 0);
        glVertex2f(i * CELL_SIZE, HEIGHT);
        glVertex2f(0, i * CELL_SIZE);
        glVertex2f(WIDTH, i * CELL_SIZE);
    }
    glEnd();

    // Draw the X's and O's
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            int index = row * GRID_SIZE + col;
            if (board[index] == CellState::CROSS) {
                // Draw an X
                glBegin(GL_LINES);
                glColor3f(1, 0, 0);
                glVertex2f(col * CELL_SIZE + 50, row * CELL_SIZE + 50);
                glVertex2f((col + 1) * CELL_SIZE - 50, (row + 1) * CELL_SIZE - 50);
                glVertex2f((col + 1) * CELL_SIZE - 50, row * CELL_SIZE + 50);
                glVertex2f(col * CELL_SIZE + 50, (row + 1) * CELL_SIZE - 50);
                glEnd();
            }
            else if (board[index] == CellState::CIRCLE) {
                // Draw a circle
                glBegin(GL_LINE_LOOP);
                glColor3f(0, 1, 0);
                for (int i = 0; i < 360; i += 10) {
                    float angle = i * 3.14159 / 180.0;
                    float x = col * CELL_SIZE + 100 + 75 * cos(angle);
                    float y = row * CELL_SIZE + 100 + 75 * sin(angle);
                    glVertex2f(x, y);
                }
                glEnd();
            }
        }
    }

    glutSwapBuffers();
}


// Struct to store the move and its corresponding score
struct Move {
    int index;
    int score;
};

// Recursive minimax function that returns the best move and its score
Move minimax(CellState player, int depth) {
    // Base case: return score if game is over or maximum depth is reached
    if (gameState != GameState::PLAYING || depth == 0) {
        int score = evaluate(player);
		Move temp;
		temp.index = -1;
		temp.score  = score;
        return temp;
    }

    // Initialize best move and its score based on the player
    Move bestMove;
    if (player == CellState::CROSS) {
        bestMove.score = -1000;
    }
    else {
        bestMove.score = 1000;
    }

    // Loop through available moves and recursively call minimax function
    for (int i = 0; i < 9; i++) {
        if (board[i] == CellState::EMPTY) {
            board[i] = player;
            Move currentMove;
            currentMove.index = i;
            currentMove.score = minimax(setPlayer(player), depth - 1).score;
            board[i] = CellState::EMPTY;

            // Update best move and its score based on the player
            if (player == CellState::CROSS) {
                if (currentMove.score > bestMove.score) {
                    bestMove = currentMove;
                }
            }
            else {
                if (currentMove.score < bestMove.score) {
                    bestMove = currentMove;
                }
            }
        }
    }

    return bestMove;
}

// AI function that returns the best move for the given player
int getBestMove(CellState player, int depth) {
    return minimax(player, depth).index;
}

// will check whether there is turn of AI to make on board or not and call the neceessary functions for turn
void update() 
{	
	// if the game is in playing mode and there is turn of AI 
    if (currentPlayer == CellState::CIRCLE && gameState == GameState::PLAYING) 
	{
		int index = getBestMove(CellState::CIRCLE, possibilities_against_AI-1);

		//just for debugging below statement
		cout<<endl<<possibilities_against_AI<<" "<<index;

		//if there is some location empty on board
		if (board[index] == CellState::EMPTY)
		{
			makeMove(index,CellState::CIRCLE); //circle known as AI player turn
			
			// after each move is made there will be n - 2 choices will be remained for the next turn to be made by the AI player after if the human turn is done next
			if(possibilities_against_AI >= 3) possibilities_against_AI -= 2; 

			// if the remaining turns are 2 or 1 on board then the depth for the algorithm or child of the tree will be 2 or 1 remaining
			if(possibilities_against_AI < 3) 	possibilities_against_AI = 2;

			//switch the turn to the next player
			currentPlayer = setPlayer(currentPlayer);
		}	

    }
	
	
	glutSwapBuffers();
	glutPostRedisplay();
}


// Reset the game setting to start the game from over again
void ResetGame()
{
	//set game again to playing mode
	gameState = GameState::PLAYING;

	//randomize player turns
	srand(time(0));
	int turn = rand() % 2;
	cout<<endl<<turn;
	if( turn == 1 )
		currentPlayer = CellState::CIRCLE;
	else
		currentPlayer = CellState::CROSS;


	//Reset the board
	board = emptyState;
}

// Game Screen if the game is finished what result to draw on screen
// resultString is generated and decided inn makeMove() function
void resultScreen() 
{
	Sleep(2000);	
	glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
	int fontHeight  = 18; ; // set color to white
    
	const char* text = ""; // text to be displayed

	if(resultString == "AI_WON")
	{
		text = "You Failed!"; // text to be displayed
		glColor3f(1.0f, 0.0f, 0.0f); // set color to red
	}
	else if(resultString == "PLAYER_WON")
	{
		text = "You Won!";
		glColor3f(0.0f, 1.0f, 0.0f); // set color to green
	}
	else if(resultString == "DRAWN")
	{
		text = "Game Drawn!";
		glColor3f(1.0f, 1.0f, 0.0f); // set color to yellow
	}

	//centring the text 
		float x = ((WIDTH - (2 * sizeof(text)) ) / 2 );
		float y = (HEIGHT - (2*fontHeight))  / 2;

	glRasterPos2f(x, y); // set position of text


    // loop through each character in text and display it
    for (const char* c = text; *c != '\0'; c++) {
		glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);
    }
	


	//Reset the game
	ResetGame();

	
	glutSwapBuffers();
	glutPostRedisplay();
	
	Sleep(1000);

	
	glutSwapBuffers();
	glutPostRedisplay();

}


/* Handler for window-repaint event. Called back when the window first appears and
   whenever the window needs to be re-painted. */
void display() 
{
    glClearColor(0, 0, 0, 1);
	glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
	glutSwapBuffers();
	drawBoard();
		
	if(gameState != GameState::PLAYING) resultScreen();

}

// Handle mouse click event
void onMouseClick(int button, int state, int x, int y) 
{
    if (gameState == GameState::PLAYING && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) 
	{
        int col = x / CELL_SIZE;
        int row = (HEIGHT - y) / CELL_SIZE;
        int index = row * GRID_SIZE + col;
        if (board[index] == CellState::EMPTY) 
		{
            makeMove(index, currentPlayer);
			currentPlayer = setPlayer(currentPlayer);
        }
    }
}

/* Handler for window re-size event. Called back when the window first appears and
   whenever the window is re-sized with its new width and height */
void reshape(GLsizei w, GLsizei h) 
{
	cout<<"asdsad";
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
	// Enable perspective projection with fovy, aspect, zNear and zFar
	//gluPerspective(4.0f, GLfloat(w/h), 0.1f, 10.0f);
    gluOrtho2D(0, WIDTH, 0, HEIGHT);
    glMatrixMode(GL_MODELVIEW);
}



//Intro window settings enable
void IntroSettingsEnable()
{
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
}

//Intro window settings disable
void IntroSettingsDisable()
{
		// enable texture mapping
		glDisable(GL_TEXTURE_2D);

		// enable depth testing
		glDisable(GL_DEPTH_TEST);
}

//responsible for window switching
void switchWindow(int value)
{
	AnimateWindow::duration += value;
	AnimateWindow::angle += 1.0f;
		if (AnimateWindow::angle > 360.0f)
			AnimateWindow::angle -= 360.0f;
		cout<<AnimateWindow::duration<<"\t";
	if(AnimateWindow::duration >= 1500)
	{
		// Set up the OpenGL context
		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		glOrtho(0, WIDTH, 0, HEIGHT, -1.0, 1.0);
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		
		gluLookAt(0.0, -0.0, 1.0f, -0.0f, 0.0, 0.0f, 0.0f, 1.0f, 0.0f);

		//Reset The Game Variables
		ResetGame();
		glutDisplayFunc(display);

		glutMouseFunc(onMouseClick);
		// This below method is which we can call as AI agent 
		// which always check for its turn and make to win the game
		glutIdleFunc(update);
		glutReshapeFunc(reshape);
		
		IntroSettingsDisable();
		return;
	}

	glutPostRedisplay();
	glutTimerFunc(25,switchWindow,25);
}


// Initialize OpenGL and start the game
int main(int argc, char** argv) 
{
    glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DEPTH | GLUT_SINGLE | GLUT_RGB | GLUT_MULTISAMPLE);
    glutInitWindowSize(WIDTH, HEIGHT);
	glutInitWindowPosition(windowX,windowY);
    glutCreateWindow("Tic Tac Toe AI");


	
    // Register callbacks
	glutDisplayFunc(AnimateWindow::display);
	glutReshapeFunc(AnimateWindow::reshape);
	AnimateWindow::PlayBackgroundSound();

	//after a certain time switch the window
	glutTimerFunc(25,switchWindow,25);

    
    //Enabling intro
	IntroSettingsEnable();
	

    // Enter the main loop
    glutMainLoop();
    

	return 0;
}


