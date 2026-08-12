#include <windows.h>													// Header File For The Windows Library
#include <gl/gl.h>														// Header File For The OpenGL32 Library
#include <gl/glu.h>														// Header File For The GLu32 Library
#include <gl\glaux.h>													// Header File For The Glaux Library
#include <stdarg.h>														// Header File For Variable Argument Routines
#include "menu.h"														// Header File For The NeHeGL Basecode
#include <fstream>
#include <string>
using namespace std;

GLuint	texture[35];			// Storage For Textures
GLuint	loop;					// Generic Loop Variable

AUX_RGBImageRec *LoadBMP(char *Filename)				// Loads A Bitmap Image
{
	FILE *File=NULL;									// File Handle

	if (!Filename){										// Make Sure A Filename Was Given
		return NULL;									// If Not Return NULL
	}

	File=fopen(Filename,"r");							// Check To See If The File Exists

	if (File){											// Does The File Exist?
		fclose(File);									// Close The Handle
		return auxDIBImageLoad(Filename);				// Load The Bitmap And Return A Pointer
	}

	return NULL;										// If Load Failed Return NULL
}
int LoadGLTextures()									// Load Bitmaps And Convert To Textures
{
	int Status=FALSE;									// Status Indicator
	AUX_RGBImageRec *TextureImage[35];					// Create Storage Space For The Textures
	memset(TextureImage,0,sizeof(void *)*35);           // Set The Pointer To NULL

	// Load The Bitmap, Check For Errors, If Bitmaps are Not Found Quit
	if ((TextureImage[0]=LoadBMP("Data/MainMenuBanner.bmp"))		/*Begin Main Menu	*/
		&&(TextureImage[1]=LoadBMP("Data/MainSinglePlayer.bmp"))
		&&(TextureImage[2]=LoadBMP("Data/MainMultiPlayer.bmp")) 
		&&(TextureImage[3]=LoadBMP("Data/MainLoadGame.bmp")) 
		&&(TextureImage[4]=LoadBMP("Data/MainSettings.bmp")) 
		&&(TextureImage[5]=LoadBMP("Data/MainVisualOptions.bmp"))
		&&(TextureImage[6]=LoadBMP("Data/MainExit.bmp"))
		&&(TextureImage[7]=LoadBMP("Data/StickMan.bmp"))
		&&(TextureImage[8]=LoadBMP("Data/VSResolution.bmp"))		/*End Main Menu		*/
		&&(TextureImage[9]=LoadBMP("Data/VSColorDepth.bmp"))		/*Begin VS Menu		*/
		&&(TextureImage[10]=LoadBMP("Data/VSAntiAliasing.bmp"))
		&&(TextureImage[11]=LoadBMP("Data/VSFullScreen.bmp"))		
		&&(TextureImage[12]=LoadBMP("Data/VS800x600.bmp"))		
		&&(TextureImage[13]=LoadBMP("Data/VS1024x768.bmp"))		
		&&(TextureImage[14]=LoadBMP("Data/VS1280x1024.bmp"))		
		&&(TextureImage[15]=LoadBMP("Data/VS16Bit.bmp"))
		&&(TextureImage[16]=LoadBMP("Data/VS24Bit.bmp"))
		&&(TextureImage[17]=LoadBMP("Data/VS32Bit.bmp"))
		&&(TextureImage[18]=LoadBMP("Data/VS1x.bmp"))		
		&&(TextureImage[19]=LoadBMP("Data/VS2x.bmp"))		
		&&(TextureImage[20]=LoadBMP("Data/VS4x.bmp"))				/*End VS Menu		*/
		&&(TextureImage[21]=LoadBMP("Data/Off.bmp"))
		&&(TextureImage[22]=LoadBMP("Data/On.bmp"))
		&&(TextureImage[23]=LoadBMP("Data/GSLeft.bmp"))				/*Begin GS Menu		*/
		&&(TextureImage[24]=LoadBMP("Data/GSRight.bmp"))
		&&(TextureImage[25]=LoadBMP("Data/GSJump.bmp"))
		&&(TextureImage[26]=LoadBMP("Data/GSDuck.bmp"))
		&&(TextureImage[27]=LoadBMP("Data/GSPunch.bmp"))
		&&(TextureImage[28]=LoadBMP("Data/GSKick.bmp"))
		&&(TextureImage[29]=LoadBMP("Data/GSBlock.bmp"))
		&&(TextureImage[30]=LoadBMP("Data/ButtonBG.bmp"))			/*End GS Menu		*/
		
		){		
	
		Status=TRUE;                            // Set The Status To TRUE
		glGenTextures(35, &texture[0]);          // Create Textures

		for (loop=0; loop<31; loop++){
			glBindTexture(GL_TEXTURE_2D, texture[loop]);
			glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
			glTexImage2D(GL_TEXTURE_2D, 0, 3, TextureImage[loop]->sizeX, TextureImage[loop]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, TextureImage[loop]->data);
		}
	}
	for (loop=0; loop<35; loop++){
		if (TextureImage[loop])	{						// If Texture Exists
			if (TextureImage[loop]->data){				// If Texture Image Exists
				free(TextureImage[loop]->data);			// Free The Texture Image Memory
			}
			
			free(TextureImage[loop]);					// Free The Image Structure
		}
	}

	return Status;										// Return The Status
}
int DrawGLSceneMain(int cnt)									// Here's where first menu screen is drawn
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// Clear The Screen And The Depth Buffer
	glLoadIdentity();									// Reset The View
	glTranslatef(0.0f,0.0f,-10.0f);

	draw_button(texture[0], -3.5f,  2.25f, 3.5f,  2.25f, 3.5f,  3.5f,  -3.5f,  3.5f);
	draw_button(texture[1], -1.0f,  1.0f,  1.0f,  1.0f,  1.0f,  1.5f,  -1.0f,  1.5f);
	draw_button(texture[2], -1.0f,  0.25f, 1.0f,  0.25f, 1.0f,  0.75f, -1.0f,  0.75f);
	draw_button(texture[3], -1.0f, -0.5f,  1.0f, -0.5f,  1.0f,  0.0f,  -1.0f,  0.0f);
	draw_button(texture[4], -1.0f, -1.25f, 1.0f, -1.25f, 1.0f, -.75f,  -1.0f, -.75f);
	draw_button(texture[5], -1.0f, -2.0f,  1.0f, -2.0f,  1.0f, -1.5f,  -1.0f, -1.5f);
	draw_button(texture[6], -1.0f, -2.75f, 1.0f, -2.75f, 1.0f, -2.25f, -1.0f, -2.25f);

	switch(cnt){
		case(1):
			draw_button(texture[7], -1.75f,  1.0f,  -1.25f,  1.0f,  -1.25f,  1.5f,  -1.75f,  1.5f);
			break;
		case(2):
			draw_button(texture[7], -1.75f,  0.25f, -1.25f,  0.25f, -1.25f,  0.75f, -1.75f,  0.75f);
			break;
		case(3):
			draw_button(texture[7], -1.75f, -0.5f,  -1.25f, -0.5f,  -1.25f,  0.0f,  -1.75f,  0.0f);
			break;
		case(4):
			draw_button(texture[7], -1.75f, -1.25f, -1.25f, -1.25f, -1.25f, -.75f,  -1.75f, -.75f);
			break;
		case(5):
			draw_button(texture[7], -1.75f, -2.0f,  -1.25f, -2.0f,  -1.25f, -1.5f,  -1.75f, -1.5f);
			break;
		case(6):
			draw_button(texture[7], -1.75f, -2.75f, -1.25f, -2.75f, -1.25f, -2.25f, -1.75f, -2.25f);
			break;
		default:
			break;
	}

	return TRUE;										// Keep Going
}
int DrawGLSceneGS(int cnt, string left, string right, string jump, string duck, string punch, string kick, string block, string sound) // Here's where Game Settings menu screen is drawn
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// Clear The Screen And The Depth Buffer
	glLoadIdentity();									// Reset The View
	glTranslatef(0.0f,0.0f,-10.0f);

	draw_button(texture[23], -3.00f,  1.70f, -1.00f,  1.70f, -1.00f,  2.20f, -3.00f,  2.20f);
	draw_button(texture[24], -3.00f,  1.05f, -1.00f,  1.05f, -1.00f,  1.55f, -3.00f,  1.55f);
	draw_button(texture[25], -3.00f,  0.40f, -1.00f,  0.40f, -1.00f,  0.90f, -3.00f,  0.90f);
	draw_button(texture[26], -3.00f, -0.25f, -1.00f, -0.25f, -1.00f,  0.25f, -3.00f,  0.25f);
	draw_button(texture[27], -3.00f, -0.90f, -1.00f, -0.90f, -1.00f, -0.40f, -3.00f, -0.40f);
	draw_button(texture[28], -3.00f, -1.55f, -1.00f, -1.55f, -1.00f, -1.05f, -3.00f, -1.05f);
	draw_button(texture[29], -3.00f, -2.20f, -1.00f, -2.20f, -1.00f, -1.70f, -3.00f, -1.70f);
	draw_button(texture[30], -3.00f, -2.85f, -1.00f, -2.85f, -1.00f, -2.35f, -3.00f, -2.35f);		
	draw_button(texture[6] , -1.50f, -3.50f,  0.50f, -3.50f,  0.50f, -3.00f, -1.50f, -3.00f);

	// Position The Text On The Screen
	//glRasterPos2f(-0.45f+0.05f*float(cos(cnt1)), 0.32f*float(sin(cnt2)));
 	//glPrint("Sound", cnt1);	// Print GL Text To The Screen

/*
	if (fs == 0){			draw_button(texture[21],  0.00f, -1.25f,  2.00f, -1.25f,  2.00f, -0.75f,  0.00f, -0.75f); }
	else if (fs == 1){		draw_button(texture[22],  0.00f, -1.25f,  2.00f, -1.25f,  2.00f, -0.75f,  0.00f, -0.75f); }
	if (aa == 1){			draw_button(texture[18],  0.00f, -0.50f,  2.00f, -0.50f,  2.00f,  0.00f,  0.00f,  0.00f); }
	else if (aa == 2){		draw_button(texture[19],  0.00f, -0.50f,  2.00f, -0.50f,  2.00f,  0.00f,  0.00f,  0.00f); }
	else if (aa == 4){		draw_button(texture[20],  0.00f, -0.50f,  2.00f, -0.50f,  2.00f,  0.00f,  0.00f,  0.00f); }
	if (cd == 16){			draw_button(texture[15],  0.00f,  0.25f,  2.00f,  0.25f,  2.00f,  0.75f,  0.00f,  0.75f); }
	else if (cd == 24){		draw_button(texture[16],  0.00f,  0.25f,  2.00f,  0.25f,  2.00f,  0.75f,  0.00f,  0.75f); }
	else if (cd == 32){		draw_button(texture[17],  0.00f,  0.25f,  2.00f,  0.25f,  2.00f,  0.75f,  0.00f,  0.75f); }
	if (res == 800){		draw_button(texture[12],  0.00f,  1.00f,  2.00f,  1.00f,  2.00f,  1.50f,  0.00f,  1.50f); }
	else if (res == 1024){	draw_button(texture[13],  0.00f,  1.00f,  2.00f,  1.00f,  2.00f,  1.50f,  0.00f,  1.50f); }	
	else if (res == 1280){	draw_button(texture[14],  0.00f,  1.00f,  2.00f,  1.00f,  2.00f,  1.50f,  0.00f,  1.50f); }
*/
	switch(cnt){
		case(1):
			draw_button(texture[7], -3.75f,  1.70f, -3.25f,  1.70f, -3.25f,  2.20f, -3.75f,  2.20f);
			break;
		case(2):
			draw_button(texture[7], -3.75f,  1.05f, -3.25f,  1.05f, -3.25f,  1.55f, -3.75f,  1.55f);
			break;
		case(3):
			draw_button(texture[7], -3.75f,  0.40f, -3.25f,  0.40f, -3.25f,  0.90f, -3.75f,  0.90f);
			break;
		case(4):
			draw_button(texture[7], -3.75f, -0.25f, -3.25f, -0.25f, -3.25f,  0.25f, -3.75f,  0.25f);
			break;
		case(5):
			draw_button(texture[7], -3.75f, -0.90f, -3.25f, -0.90f, -3.25f, -0.40f, -3.75f, -0.40f);
			break;
		case(6):
			draw_button(texture[7], -3.75f, -1.55f, -3.25f, -1.55f, -3.25f, -1.05f, -3.75f, -1.05f);
			break;
		case(7):
			draw_button(texture[7], -3.75f, -2.20f, -3.25f, -2.20f, -3.25f, -1.70f, -3.75f, -1.70f);
			break;
		case(8):
			draw_button(texture[7], -3.75f, -2.85f, -3.25f, -2.85f, -3.25f, -2.35f, -3.75f, -2.35f);
			break;
		case(9):
			draw_button(texture[7], -3.75f, -3.50f, -3.25f, -3.50f, -3.25f, -3.00f, -3.75f, -3.00f);
			break;
		default:
			break;
	}

	return TRUE;										// Keep Going
}
int DrawGLSceneVS(int cnt, int res, int cd, int aa, int fs )									// Here's where Visual Settings menu screen is drawn
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// Clear The Screen And The Depth Buffer
	glLoadIdentity();									// Reset The View
	glTranslatef(0.0f,0.0f,-10.0f);

	draw_button(texture[8] , -3.00f,  1.00f, -1.00f,  1.00f, -1.00f,  1.50f, -3.00f,  1.50f);
	draw_button(texture[9] , -3.00f,  0.25f, -1.00f,  0.25f, -1.00f,  0.75f, -3.00f,  0.75f);
	draw_button(texture[10], -3.00f, -0.50f, -1.00f, -0.50f, -1.00f,  0.00f, -3.00f,  0.00f);
	draw_button(texture[11], -3.00f, -1.25f, -1.00f, -1.25f, -1.00f, -0.75f, -3.00f, -0.75f);
	draw_button(texture[6] , -1.50f, -2.00f,  0.50f, -2.00f,  0.50f, -1.50f, -1.50f, -1.50f);

	if (fs == 0){			draw_button(texture[21],  0.00f, -1.25f,  2.00f, -1.25f,  2.00f, -0.75f,  0.00f, -0.75f); }
	else if (fs == 1){		draw_button(texture[22],  0.00f, -1.25f,  2.00f, -1.25f,  2.00f, -0.75f,  0.00f, -0.75f); }
	if (aa == 1){			draw_button(texture[18],  0.00f, -0.50f,  2.00f, -0.50f,  2.00f,  0.00f,  0.00f,  0.00f); }
	else if (aa == 2){		draw_button(texture[19],  0.00f, -0.50f,  2.00f, -0.50f,  2.00f,  0.00f,  0.00f,  0.00f); }
	else if (aa == 4){		draw_button(texture[20],  0.00f, -0.50f,  2.00f, -0.50f,  2.00f,  0.00f,  0.00f,  0.00f); }
	if (cd == 16){			draw_button(texture[15],  0.00f,  0.25f,  2.00f,  0.25f,  2.00f,  0.75f,  0.00f,  0.75f); }
	else if (cd == 24){		draw_button(texture[16],  0.00f,  0.25f,  2.00f,  0.25f,  2.00f,  0.75f,  0.00f,  0.75f); }
	else if (cd == 32){		draw_button(texture[17],  0.00f,  0.25f,  2.00f,  0.25f,  2.00f,  0.75f,  0.00f,  0.75f); }
	if (res == 800){		draw_button(texture[12],  0.00f,  1.00f,  2.00f,  1.00f,  2.00f,  1.50f,  0.00f,  1.50f); }
	else if (res == 1024){	draw_button(texture[13],  0.00f,  1.00f,  2.00f,  1.00f,  2.00f,  1.50f,  0.00f,  1.50f); }	
	else if (res == 1280){	draw_button(texture[14],  0.00f,  1.00f,  2.00f,  1.00f,  2.00f,  1.50f,  0.00f,  1.50f); }

	switch(cnt){
		case(1):
			draw_button(texture[7], -3.75f,  1.00f, -3.25f,  1.00f, -3.25f,  1.50f, -3.75f,  1.50f);
			break;
		case(2):
			draw_button(texture[7], -3.75f,  0.25f, -3.25f,  0.25f, -3.25f,  0.75f, -3.75f,  0.75f);
			break;
		case(3):
			draw_button(texture[7], -3.75f, -0.50f, -3.25f, -0.50f, -3.25f,  0.00f, -3.75f,  0.00f);
			break;
		case(4):
			draw_button(texture[7], -3.75f, -1.25f, -3.25f, -1.25f, -3.25f, -0.75f, -3.75f, -0.75f);
			break;
		case(5):
			draw_button(texture[7], -3.75f, -2.00f, -3.25f, -2.00f, -3.25f, -1.50f, -3.75f, -1.50f);
			break;
		default:
			break;
	}

	return TRUE;										// Keep Going
}
int DrawGLSceneClear(GLvoid)									// Here's where first menu screen is drawn
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// Clear The Screen And The Depth Buffer
	glLoadIdentity();									// Reset The View
	glTranslatef(0.0f,0.0f,-10.0f);
	return TRUE;										// Keep Going
}
int read_vconfig(int vs)			//reads the config file, vs denotes which visual setting is it looking for.
{
	ifstream iconfig;
	string temp = "";
	iconfig.open("vconfig.sn");
	int resX, resY, bits, aa, fs;
	if ((!iconfig) || (iconfig.eof()) ){
		switch (vs){
		case 0:
			return 800;
		case 1:
			return 600;
		case 2:
			return 16;
		case 3:
			return 0;
		case 4:
			return 0;
		default:
			return 0;
		}
	}
	else{
		switch (vs){
		case 0:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "resolx"){
					iconfig >>temp;
					if ((temp != "800") && (temp != "1024") && (temp != "1280")){
						resX = 800;
					}
					else resX = atoi(temp.c_str());

					return resX;
				}
				else resX = 800;
			}
			return resX;
			break;
		case 1:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "resolx"){
					iconfig >>temp;
					if ((temp != "800") && (temp != "1024") && (temp != "1280")){
						resY = 600;
					}
					else if (temp == "800"){
						resY = 600;
					}
					else if (temp == "1024"){
						resY = 768;
					}
					else if (temp == "1280"){
						resY = 1024;
					}
					return resY;
				}
				else resY = 600;
			}
			return resY;
			break;
		case 2:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "depth"){
					iconfig >>temp;
					if ((temp != "16") && (temp != "24") && (temp != "32")){
						bits = 16;
					}
					else bits = atoi(temp.c_str());

					return bits;
				}				
				else bits = 16;
			}
			return bits;
			break;
		case 3:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "aalias"){
					iconfig >>temp;
					if ((temp != "0") && (temp != "1") && (temp != "2") && (temp != "4")){
						aa = 1;
					}
					else aa = atoi(temp.c_str());

					return aa;
				}			
				else aa = 1;
			}
			return aa;
			break;
		case 4:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "fullscreen"){
					iconfig >>temp;
					if ((temp != "0") && (temp != "1")){
						fs = 0;
					}
					else fs = atoi(temp.c_str());
					return fs;
				}			
				else fs = 0;
			}
			return fs;
			break;
		default:
			break;
		}
	}
	return 0;
}

void write_vconfig(int res, int cd, int aa, int fs)
{
	ofstream oconfig;
	oconfig.open("vconfig.sn");

	oconfig <<"resolx " <<res <<endl;
	oconfig <<"depth " <<cd <<endl;
	oconfig <<"aalias " <<aa <<endl;
	oconfig <<"fullscreen " <<fs <<endl;

	oconfig.close();
}

string read_sconfig(int gs)			//reads the config file, vs denotes which visual setting is it looking for.
{
	ifstream iconfig;
	string temp = "";
	iconfig.open("sconfig.sn");
	string l, r, j, d, p, k, b, s;

	if ((!iconfig) || (iconfig.eof()) ){
		switch (gs){
		case 0:				//left
			return 0;
		case 1:				//right
			return 0;
		case 2:				//jump
			return 0;
		case 3:				//duck
			return 0;
		case 4:				//punch
			return 0;
		case 5:				//kick
			return 0;
		case 6:				//block
			return 0;
		case 7:				//sound
			return "FALSE";
		default:
			return 0;
		}
	}
	else{
		switch (gs){
		case 0:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "left"){
					iconfig >>temp;
					l = temp;
				}
			}
			return l;
			break;
		case 1:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "right"){
					iconfig >>temp;
					r = temp;
				}
			}
			return r;
			break;
		case 2:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "jump"){
					iconfig >>temp;
					j = temp;
				}
			}
			return j;
			break;
		case 3:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "duck"){
					iconfig >>temp;
					d = temp;
				}
			}
			return d;
			break;
		case 4:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "punch"){
					iconfig >>temp;
					p = temp;
				}
			}
			return p;
			break;
		case 5:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "kick"){
					iconfig >>temp;
					k = temp;
				}
			}
			return k;
			break;
		case 6:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "block"){
					iconfig >>temp;
					b = temp;
				}
			}
			return b;
			break;
		case 7:
			while (!iconfig.eof()){
				iconfig >> temp;
				if (temp == "sound"){
					iconfig >>temp;
					if (temp == "0"){ s = "FALSE";}
					else if (temp == "1"){ s = "TRUE";}
					else s = "FALSE";
				}			
				else s = "FALSE";
			}
			return s;
			break;
		default:
			break;
		}
	}
	return 0;
}

void draw_button(GLuint	texture, GLfloat BLx, GLfloat BLy, GLfloat BRx, GLfloat BRy, GLfloat TRx, GLfloat TRy, GLfloat TLx, GLfloat TLy)
{
	glBindTexture(GL_TEXTURE_2D, texture);

	glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex3f( BLx, BLy,  1.0f);		//BL
		glTexCoord2f(1.0f, 0.0f); glVertex3f( BRx, BRy,  1.0f);		//BR
		glTexCoord2f(1.0f, 1.0f); glVertex3f( TRx, TRy,  1.0f);		//TR
		glTexCoord2f(0.0f, 1.0f); glVertex3f( TLx, TLy,  1.0f);		//TL
	glEnd();
}
bool itob(int alpha)
{
	if (alpha == 0)
		return FALSE;
	else if (alpha == 1)
		return TRUE;
	else
		return FALSE;
}
