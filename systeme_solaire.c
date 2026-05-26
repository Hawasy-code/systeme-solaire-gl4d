/*!\file window.c
 * \brief GL4Dummies, exemple simple 3D avec GL4Dummies
 * \author Farès BELHADJ, amsi@up8.edu
 * \date jannuary 20, 2025
 */

#include <GL4D/gl4du.h>
#include <SDL_opengl.h>
#include <GL4D/gl4duw_SDL2.h>
#include <GL4D/gl4dm.h>
#include <GL4D/gl4dg.h>
#include <GL4D/gl4dp.h>
#include <GL4D/gl4dh.h>
#include <SDL_ttf.h>
#include <SDL_image.h>
#include "audioHelper.h"

static void init(void);
static void draw(void);
static void quit(void);
static void les_objets(double dt);
static void update_audio(void);
static float _audio_amp = 0.0f;


/* on créé une variable pour stocker l'identifiant du programme GPU */
static GLuint _pId = 0;
/* on créé une variable pour stocker l'identifiant de la géométrie d'un sphere GL4D */
static GLuint _circle = 0;
static GLuint _texIds[7] = {0}; /* une texture par planète + soleil */


void systeme_solaire(int state){
  switch(state) {
  case GL4DH_INIT:
    init();
    return;
  case GL4DH_FREE:
    quit();
    return;
  case GL4DH_UPDATE_WITH_AUDIO:
    update_audio();
    return;
  default: /* GL4DH_DRAW */
    draw();
    return;
  }
}



/* initialise des paramètres GL et GL4D */
void init(void) {
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  /* activer l'utilisation du depth test */
  glEnable(GL_DEPTH_TEST);
  /* on active le rendu en mode fil de fer */
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  /* générer un sphere en GL4D */
  _circle = gl4dgGenSpheref(20, 20);
  /* créer un programme GPU pour OpenGL (en GL4D) */
  _pId = gl4duCreateProgram("<vs>shaders/spheres.vs", "<fs>shaders/spheres.fs", NULL);
  /* chargement des textures */
  const char *fichiers[] = {
      "images/soleil.jpg",
      "images/mercure.jpg",
      "images/venus.jpg",
      "images/terre.jpg",
      "images/mars.jpg",
      "images/jupiter.jpg",
      "images/saturne.jpg"
  };
  glGenTextures(7, _texIds);
  for(int i = 0; i < 7; i++) {
      SDL_Surface *s = IMG_Load(fichiers[i]);
      assert(s);
      SDL_Surface *d = SDL_CreateRGBSurface(0, s->w, s->h, 32,
                      R_MASK, G_MASK, B_MASK, A_MASK);
      SDL_BlitSurface(s, NULL, d, NULL);
      SDL_FreeSurface(s);
      glBindTexture(GL_TEXTURE_2D, _texIds[i]);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, d->w, d->h,
                  0, GL_RGBA, GL_UNSIGNED_BYTE, d->pixels);
      SDL_FreeSurface(d);
  }
  glBindTexture(GL_TEXTURE_2D, 0);
  /* créer dans GL4D une matrice qui s'appelle model ; matrice de
     modélisation qu'on retrouvera dans le vertex shader */
  gl4duGenMatrix(GL_FLOAT, "model");
  /* créer dans GL4D une matrice qui s'appelle view ; matrice de
     vue qu'on retrouvera dans le vertex shader */
  gl4duGenMatrix(GL_FLOAT, "view");
  /* créer dans GL4D une matrice qui s'appelle proj ; matrice de
     projection qu'on retrouvera dans le vertex shader */
  gl4duGenMatrix(GL_FLOAT, "proj");
  /* binder (mettre au premier plan, "en courante" ou "en active") la matrice proj */
  gl4duBindMatrix("proj");
  /* mettre la matrice identité (celle qui ne change rien) dans la matrice courante */
  gl4duLoadIdentityf();
  GLint vp[4];
  glGetIntegerv(GL_VIEWPORT, vp);
  /* combiner la matrice courante avec une matrice de projection en
     perspective. Voir le support de cours pour les six paramètres :
     left, right, bottom, top, near, far */
  gl4duFrustumf(-1, 1, -vp[3]/(GLfloat)vp[2], vp[3]/(GLfloat)vp[2], 1.0, 200.0);

}

static void les_objets(double dt) {
  GLint couleur_loc = glGetUniformLocation(_pId, "couleur");
  
  /* binder (mettre au premier plan, "en courante" ou "en active") la
     matrice model */
  gl4duBindMatrix("model");
  
  static float angles[12] = {0};  /* un angle par planète */

/* vitesses différentes : Mercure rapide, les autres plus lentes */
float vitesses[] = {2.0f, 1.5f, 1.0f, 0.7f, 0.4f, 0.3f, 0.2f, 0.15f, 0.1f, 0.08f, 0.06f, 0.05f};

for(int i = 0; i < 6; ++i) {
    gl4duLoadIdentityf();
    gl4duRotatef(angles[i], 0, 1, 0);
    float rayons[] = {2.5f, 4.0f, 5.5f, 7.0f, 8.5f, 10.0f, 11.5f, 13.0f, 14.5f, 16.0f, 17.5f, 19.0f};
    gl4duTranslatef(0, 0, -rayons[i]);
    float pulse = 1.0f + _audio_amp * 0.3f;
    if(i == 0)      gl4duScalef(0.7f*pulse, 0.7f*pulse, 0.7f*pulse);
    else if(i == 1) gl4duScalef(0.9f*pulse, 0.9f*pulse, 0.9f*pulse);
    else if(i == 2) gl4duScalef(0.9f*pulse, 0.9f*pulse, 0.9f*pulse);
    else if(i == 3) gl4duScalef(0.8f*pulse, 0.8f*pulse, 0.8f*pulse);
    else            gl4duScalef(1.1f*pulse, 1.1f*pulse, 1.1f*pulse);
    gl4duSendMatrices();
    if(i == 0)      glUniform4f(couleur_loc, 0.8f, 0.4f, 0.1f, 1.0f);
    else if(i == 1) glUniform4f(couleur_loc, 0.9f, 0.7f, 0.3f, 1.0f);
    else if(i == 2) glUniform4f(couleur_loc, 0.0f, 0.4f, 1.0f, 1.0f);
    else if(i == 3) glUniform4f(couleur_loc, 0.8f, 0.2f, 0.1f, 1.0f);
    else            glUniform4f(couleur_loc, 0.6f, 0.5f, 0.4f, 1.0f);
    /* appliquer la texture selon la planète (i+1 car 0=soleil) */
    glActiveTexture(GL_TEXTURE0);
    if(i < 6)
    glBindTexture(GL_TEXTURE_2D, _texIds[i + 1]);
    else
    glBindTexture(GL_TEXTURE_2D, _texIds[6]); /* saturne par défaut */
    glUniform1i(glGetUniformLocation(_pId, "tex"), 0);
    glUniform1i(glGetUniformLocation(_pId, "text"), 1);
    gl4dgDraw(_circle);
    glUniform1i(glGetUniformLocation(_pId, "text"), 0);
    
    angles[i] += vitesses[i] * 60.0f * dt;
}
}

static void update_audio(void) {
  Uint8 *stream = ahGetAudioStream();
  int    len    = ahGetAudioStreamLength();
  if(!stream || len <= 0) { _audio_amp = 0.0f; return; }
  Sint16 *s   = (Sint16*)stream;
  int     nb  = len / 2;
  float   sum = 0.0f;
  for(int i = 0; i < nb; i++)
    sum += fabsf((float)s[i] / 32768.0f);
  _audio_amp = (sum / (float)nb) * 5.0f;
  if(_audio_amp > 1.0f) _audio_amp = 1.0f;
}

void draw(void) {
  
  /* BLOC de récupération du temps */
  static double pt = -1.0;
  double t, dt;
  if (pt < 0.0)
    pt = gl4dGetElapsedTime();
  dt = ((t = gl4dGetElapsedTime()) - pt) / 1000.0;
  pt = t;
  /* fin de BLOC temps */

  /* active le cull face */
  glDisable(GL_CULL_FACE);
  /* set la couleur d'effacement OpenGL */
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  /* effacer le buffer de couleur (image) et le buffer de profondeur d'OpenGL */
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  /* utiliser le programme GPU "_pId" */
  glUseProgram(_pId);

  /* binder (mettre au premier plan, "en courante" ou "en active") la
     matrice view */
  gl4duBindMatrix("view");
  gl4duLoadIdentityf();
  /* caméra qui tourne autour du système solaire */
  static float cam_angle = 0.0f;
  cam_angle += 0.3f * dt;

  float cam_x = 15.0f * sinf(cam_angle);
  float cam_z = 15.0f * cosf(cam_angle);

  gl4duLookAtf(cam_x, 6.0f, cam_z,
              0.0f,  0.0f,  0.0f,
              0.0f,  1.0f,  0.0f);

  /*les planetes*/
  les_objets(dt);
  /* le Soleil au centre avec texture */
  gl4duBindMatrix("model");
  gl4duLoadIdentityf();
  gl4duScalef(1.5f, 1.5f, 1.5f);
  gl4duSendMatrices();
  
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, _texIds[0]);
  glUniform1i(glGetUniformLocation(_pId, "tex"), 0);
  glUniform1i(glGetUniformLocation(_pId, "text"), 1);
  gl4dgDraw(_circle);
  glUniform1i(glGetUniformLocation(_pId, "text"), 0);
  
  /* n'utiliser aucun programme GPU (pas nécessaire) */
  glUseProgram(0);

}

/* appelée lors du exit */
void quit(void) {
  glDeleteTextures(7, _texIds);
}


