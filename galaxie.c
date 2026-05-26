/*!\file galaxie.c
 * Scène de galaxie — fond étoilé avec des points blancs.
 * La caméra avance vers le centre (notre système solaire).
 * API8 2026 - Hawa SY
 */

#include <GL4D/gl4du.h>
#include <GL4D/gl4dg.h>
#include <GL4D/gl4dm.h>
#include <GL4D/gl4dh.h>
#include <GL4D/gl4duw_SDL2.h>
#include <math.h>
#include <assert.h>
#include <stdlib.h>

#define NB_ETOILES 800


static GLuint  _pId     = 0;
static GLuint  _sphere  = 0;   
static float   _pos[NB_ETOILES][3]; /* positions XYZ des étoiles     */
static double  _t0      = -1.0;

static void init(void);
static void draw(void);
static void quit(void);


void galaxie(int state) {
  switch(state) {
  case GL4DH_INIT:              init(); return;
  case GL4DH_FREE:              quit(); return;
  case GL4DH_UPDATE_WITH_AUDIO: return;
  default:                      draw(); return;
  }
}

static void init(void) {
  int i;
  GLint vp[4];

  _pId    = gl4duCreateProgram("<vs>shaders/spheres.vs",
                               "<fs>shaders/spheres.fs", NULL);
  _sphere = gl4dgGenSpheref(5, 5);

 
  gl4duGenMatrix(GL_FLOAT, "proj");
  gl4duGenMatrix(GL_FLOAT, "view");
  gl4duGenMatrix(GL_FLOAT, "model");

  gl4duBindMatrix("proj");
  gl4duLoadIdentityf();
  glGetIntegerv(GL_VIEWPORT, vp);
  gl4duFrustumf(-1, 1, -vp[3]/(GLfloat)vp[2], vp[3]/(GLfloat)vp[2], 0.5f, 300.0f);

  /* positions aleatoires des etoiles dans une grande sphere */
  srand(777);
  for(i = 0; i < NB_ETOILES; i++) {
    float angle1 = 6.2832f * gl4dmURand();
    float angle2 = 3.1416f * gl4dmURand();
    float rayon  = 30.0f + 150.0f * gl4dmURand();
    _pos[i][0]   = rayon * sinf(angle2) * cosf(angle1);
    _pos[i][1]   = rayon * cosf(angle2);
    _pos[i][2]   = rayon * sinf(angle2) * sinf(angle1);
  }

  _t0 = -1.0;
}


static void draw(void) {
  int i;
  static double pt = -1.0;
  double t, dt;
  if(pt < 0.0) pt = gl4dGetElapsedTime();
  if(_t0 < 0.0) _t0 = gl4dGetElapsedTime();
  dt = ((t = gl4dGetElapsedTime()) - pt) / 1000.0;
  pt = t;

  
  float ratio = (float)((t - _t0) / 8000.0);
  if(ratio > 1.0f) ratio = 1.0f;

  /* caméra qui avance vers le centre */
  float cam_z = 120.0f - ratio * 100.0f;

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST);

  glUseProgram(_pId);

  gl4duBindMatrix("view");
  gl4duLoadIdentityf();
  gl4duLookAtf(0.0f, 0.0f, cam_z,
               0.0f, 0.0f, 0.0f,
               0.0f, 1.0f, 0.0f);

  /* dessiner chaque etoile = petite sphere blanche */
  for(i = 0; i < NB_ETOILES; i++) {
    gl4duBindMatrix("model");
    gl4duLoadIdentityf();
    gl4duTranslatef(_pos[i][0], _pos[i][1], _pos[i][2]);
    gl4duScalef(0.20f, 0.20f, 0.20f); 
    gl4duSendMatrices();

    
    glUniform4f(glGetUniformLocation(_pId, "couleur"), 1.0f, 1.0f, 1.0f, 1.0f);
    glUniform1i(glGetUniformLocation(_pId, "text"), 0);

    gl4dgDraw(_sphere);
  }

  glUseProgram(0);
  (void)dt;
}

static void quit(void) {}