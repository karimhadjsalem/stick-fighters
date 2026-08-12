#ifndef GL_FRAMEWORK__INCLUDED
#define GL_FRAMEWORK__INCLUDED

#include <windows.h>								// Header File For Windows
#include <string>
using namespace std;

AUX_RGBImageRec *LoadBMP(char *Filename);
int LoadGLTextures();
int DrawGLSceneMain(int);
int DrawGLSceneVS(int, int, int, int, int);
int DrawGLSceneGS(int, string, string, string, string, string, string, string, string);
int DrawGLSceneClear(GLvoid);
int read_vconfig(int);
void write_vconfig(int, int, int, int);
string read_sconfig(int);
void draw_button(GLuint, GLfloat, GLfloat, GLfloat, GLfloat, GLfloat, GLfloat, GLfloat, GLfloat);
bool itob(int);

#endif												// GL_FRAMEWORK__INCLUDED
