/*Scène 5 — générique de fin en texte TTF avec fondu*/

#include <GL4D/gl4du.h>
#include <GL4D/gl4dg.h>
#include <GL4D/gl4dp.h>
#include <GL4D/gl4dh.h>
#include <GL4D/gl4duw_SDL2.h>
#include <SDL_ttf.h>
#include <SDL_opengl.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static GLuint _pId    = 0;
static GLuint _quadId = 0;
static GLuint _tId    = 0;
static double _t0     = -1.0;

static void make_credits_texture(void) {
  SDL_Color    c    = {0, 220, 255, 255};
  TTF_Font    *font = NULL;
  SDL_Surface *d    = NULL;
  SDL_Surface *s    = NULL;
  SDL_Surface *f    = NULL;
  int y;
  const char *texte =
  "SYSTEME SOLAIRE\n"
  "Demo GL4D\n"
  "Realisation : Hawa SY\n"
  "Encadrement : F. BELHADJ\n"
  "Musique : Interloper - - Kevin MacLeod\n"
  "Paris 8 - Licence Info L2\n";
  

  if(TTF_Init() == -1) return;
  font = TTF_OpenFont("DejaVuSans-Bold.ttf", 40);
  if(!font) return;
  d = TTF_RenderUTF8_Blended_Wrapped(font, texte, c, 1000);
  if(!d) { TTF_CloseFont(font); return; }
  s = SDL_CreateRGBSurface(0, d->w, d->h, 32, R_MASK, G_MASK, B_MASK, A_MASK);
  assert(s);
  SDL_BlitSurface(d, NULL, s, NULL);
  SDL_FreeSurface(d);

  /* flip vertical pour OpenGL */
  f = SDL_CreateRGBSurface(0, s->w, s->h, 32, R_MASK, G_MASK, B_MASK, A_MASK);
  assert(f);
  for(y = 0; y < s->h; y++)
    memcpy((Uint8*)f->pixels+(s->h-1-y)*f->pitch,
           (Uint8*)s->pixels+y*s->pitch, s->pitch);
  SDL_FreeSurface(s);
  s = f;

  if(_tId == 0) glGenTextures(1, &_tId);
  glBindTexture(GL_TEXTURE_2D, _tId);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, s->w, s->h,
               0, GL_RGBA, GL_UNSIGNED_BYTE, s->pixels);
  glBindTexture(GL_TEXTURE_2D, 0);
  SDL_FreeSurface(s);
  TTF_CloseFont(font);
}

void credits(int state) {
  switch(state) {
  case GL4DH_INIT:
    _pId    = gl4duCreateProgram("<vs>shaders/basic.vs",
                                 "<fs>shaders/basic.fs", NULL);
    _quadId = gl4dgGenQuadf();
    _t0     = -1.0;
    make_credits_texture();
    return;
  case GL4DH_FREE:
    if(_tId) { glDeleteTextures(1, &_tId); _tId = 0; }
    TTF_Quit();
    return;
  case GL4DH_UPDATE_WITH_AUDIO:
    return;
  default: {
    float alpha;
    if(_t0 < 0.0) _t0 = gl4dGetElapsedTime();
    alpha = (float)((gl4dGetElapsedTime()-_t0)/2000.0);
    if(alpha > 1.0f) alpha = 1.0f;

    glClearColor(0.0f, 0.0f, 0.02f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glUseProgram(_pId);
    glUniform1i(glGetUniformLocation(_pId, "inv"), 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _tId);
    glUniform1i(glGetUniformLocation(_pId, "myTexture"), 0);
    glBlendColor(1.0f, 1.0f, 1.0f, alpha);
    glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA);
    gl4dgDraw(_quadId);
    glBindTexture(GL_TEXTURE_2D, 0);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glUseProgram(0);
    return;
  }
  }
}