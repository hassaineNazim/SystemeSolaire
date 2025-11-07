#include <GL/freeglut.h>
#include <GL/glu.h>
#include <cmath>

#include <cstdio>      // pour fopen/printf
#include <direct.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


int winW = 1024, winH = 768;
float camDistance = 50.0f;
float camAngleX = 20.0f, camAngleY = 20.0f; // orbite caméra
bool pauseAnim = false;


// angles
float TerreOrbit = 0.0;
float TerreRotate = 0.0;
float LuneOrbit  = 0.0;
float MarsOrbit =0.0;
float MarsRotate = 0.0;
float NeptuneOrbit =0.0;
float NeptuneRotate = 0.0;
float MercureOrbit =0.0;
float MercureRotate = 0.0;

// vitesses
const float vitesseTerreOrbit = 10.0;
const float vitesseTerreRotate = 60.0;
const float vitesseLuneOrbit = 40.0;
const float vMarsOrbit = 8.0;
const float vMarsRotate = 70.0;
const float vNeptuneOrbit = 5.0;
const float vNeptuneRotate = 20.0;
const float vMercureOrbit =20.0;
const float vMercureRotate = 100.0;

//texture
GLuint texSoleil, texTerre, texLune, texMars, texNeptune, texMercure;

GLuint loadTexture(const char* filename) {
    int width, height, nrChannels;
    unsigned char* data = stbi_load(filename, &width, &height, &nrChannels, 0);

    if (!data) {
        printf("erreur : impossible de charger %s\n", filename);
        return 0;
    }

    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Déterminer le format d’entrée selon le nombre de canaux
    GLenum format;
    if (nrChannels == 1)
        format = GL_RED;
    else if (nrChannels == 3)
        format = GL_RGB;
    else if (nrChannels == 4)
        format = GL_RGBA;
    else
        format = GL_RGB;

    // Envoi des données à OpenGL
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0,
                 format, GL_UNSIGNED_BYTE, data);
    gluBuild2DMipmaps(GL_TEXTURE_2D, format, width, height, format, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    return textureID;
}



// initialisation
void initScene() {
    glEnable(GL_DEPTH_TEST); //ordre des objets devant/derriere
    glEnable(GL_TEXTURE_2D);

    texSoleil = loadTexture("C:\\Users\\USER\\Desktop\\SystemeSolaire\\bin\\soleil.jpg");
    texTerre  = loadTexture("C:\\Users\\USER\\Desktop\\SystemeSolaire\\bin\\terre.jpg");
    texLune   = loadTexture("C:\\Users\\USER\\Desktop\\SystemeSolaire\\bin\\lune.jpg");
    texMars   = loadTexture("C:\\Users\\USER\\Desktop\\SystemeSolaire\\bin\\mars.jpg");
    texNeptune= loadTexture("C:\\Users\\USER\\Desktop\\SystemeSolaire\\bin\\neptune.jpg");
    texMercure= loadTexture("C:\\Users\\USER\\Desktop\\SystemeSolaire\\bin\\mercury.jpg");



    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat lightAmbient[]  = {0.3f, 0.3f, 0.3f, 1.0f};  // au lieu de 0.05
    GLfloat lightDiffuse[]  = {1.0f, 0.9f, 0.8f, 1.0f};  // plus neutre, moins orangée
    GLfloat lightSpecular[] = {1.0f, 1.0f, 1.0f, 1.0f};

    glLightfv(GL_LIGHT0, GL_AMBIENT,  lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);

    GLfloat mat_amb[] = {0.2f,0.2f,0.2f,1.0f};
    GLfloat mat_dif[] = {0.8f,0.8f,0.8f,1.0f};
    GLfloat mat_spec[] = {0.8f,0.8f,0.8f,1.0f};
    GLfloat mat_shin[] = {50.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_amb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_dif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shin);

}

// affichage
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // position caméra
    float radX = camAngleX * M_PI / 180.0f;
    float radY = camAngleY * M_PI / 180.0f;
    float camX = camDistance * sin(radY) * cos(radX);
    float camY = camDistance * sin(radX);
    float camZ = camDistance * cos(radY) * cos(radX);
    gluLookAt(camX, camY, camZ,  0,0,0,  0,1,0);

    GLfloat sunPos[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, sunPos);
   // solaire
    GLUquadric* q = gluNewQuadric();
    glPushMatrix();
    glDisable(GL_LIGHTING);
    glBindTexture(GL_TEXTURE_2D, texSoleil);
    gluQuadricTexture(q, GL_TRUE);
    gluSphere(q, 2.0, 48, 48);
    glEnable(GL_LIGHTING);
    glPopMatrix();
    gluDeleteQuadric(q);

    // Terre
    GLUquadric* q1 = gluNewQuadric();
    glPushMatrix();
    glRotatef((GLfloat)TerreOrbit, 0, 1, 0);
    glTranslatef(8.0f, 0.0f, 0.0f);
    glRotatef((GLfloat)TerreRotate, 0, 1, 0);
    glBindTexture(GL_TEXTURE_2D, texTerre);
    gluQuadricTexture(q1, GL_TRUE);
    gluSphere(q1, 0.7, 48, 48);
    glPopMatrix();
    gluDeleteQuadric(q1);

    // Lune
    GLUquadric* q2 = gluNewQuadric();
    glPushMatrix();
    glRotatef((GLfloat)TerreOrbit, 0, 1, 0);
    glTranslatef(8.0f, 0.0f, 0.0f);
    glRotatef((GLfloat)LuneOrbit, 0, 1, 0);
    glTranslatef(2.0f, 0.0f, 0.0f);
    glBindTexture(GL_TEXTURE_2D, texLune);
    gluQuadricTexture(q2, GL_TRUE);
    gluSphere(q2, 0.2, 48, 48);
    glPopMatrix();
    gluDeleteQuadric(q2);

    // Mars
    GLUquadric* q4 = gluNewQuadric();
    glPushMatrix();
    glRotatef((GLfloat)MarsOrbit, 0, 1, 0);
    glTranslatef(17.0f, 0.0f, 0.0f);
    glRotatef((GLfloat)MarsRotate, 0, 1, 0);
    glBindTexture(GL_TEXTURE_2D, texMars);
    gluQuadricTexture(q4, GL_TRUE);
    gluSphere(q4, 0.7, 48, 48);
    glPopMatrix();
    gluDeleteQuadric(q4);

    // Neptune
    GLUquadric* q5 = gluNewQuadric();
    glPushMatrix();
    glRotatef((GLfloat)NeptuneOrbit, 0, 1, 0);
    glTranslatef(27.0f, 0.0f, 0.0f);
    glRotatef((GLfloat)NeptuneRotate, 0, 1, 0);
    glBindTexture(GL_TEXTURE_2D, texNeptune);
    gluQuadricTexture(q5, GL_TRUE);
    gluSphere(q5, 1.5, 48, 48);
    glPopMatrix();
    gluDeleteQuadric(q5);

    // Mercure
    GLUquadric* q6 = gluNewQuadric();
    glPushMatrix();
    glRotatef((GLfloat)MercureOrbit, 0, 1, 0);
    glTranslatef(5.0f, 0.0f, 0.0f);
    glRotatef((GLfloat)MercureRotate, 0, 1, 0);
    glBindTexture(GL_TEXTURE_2D, texMercure);
    gluQuadricTexture(q6, GL_TRUE);
    gluSphere(q6, 0.5, 48, 48);
    glPopMatrix();
    gluDeleteQuadric(q6);

    glutSwapBuffers();
}

void reshape(int w, int h) {
    winW = w; winH = h;
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (float)w/(float)h, 0.1, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

void timerFunc(int value) {
    float dt = 0.010f;

    if(!pauseAnim) {
        TerreOrbit += vitesseTerreOrbit * dt;
        TerreRotate += vitesseTerreRotate * dt;
        LuneOrbit += vitesseLuneOrbit * dt;
        MarsOrbit += vMarsOrbit * dt;
        MarsRotate += vMarsRotate * dt;
        NeptuneOrbit += vNeptuneOrbit * dt;
        NeptuneRotate += vNeptuneRotate * dt;
        MercureOrbit += vMercureOrbit * dt;
        MercureRotate += vMercureRotate * dt;


        if(TerreOrbit > 360.0) TerreOrbit -= 360.0;
        if(TerreRotate > 360.0) TerreRotate -= 360.0;
        if(LuneOrbit  > 360.0) LuneOrbit  -= 360.0;
        if(MarsOrbit > 360.0) MarsOrbit -= 360.0;
        if(MarsRotate > 360.0) MarsRotate -= 360.0;
        if(NeptuneOrbit > 360.0) NeptuneOrbit -= 360.0;
        if(NeptuneRotate > 360.0) NeptuneRotate -= 360.0;
        if(MercureOrbit > 360.0) MercureOrbit -= 360.0;
        if(MercureRotate > 360.0) MercureRotate -= 360.0;
    }
    glutPostRedisplay();
    glutTimerFunc(16, timerFunc, 0); // ~60 FPS
}


void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 27: exit(0); break;
        case ' ': pauseAnim = !pauseAnim; break;
        case 'r':
            TerreOrbit = TerreRotate = LuneOrbit = MarsOrbit = MarsRotate = NeptuneOrbit = NeptuneRotate = MercureOrbit = MercureRotate = 0.0; break;
        case 'a': camAngleX += 2.0f; break;
        case 'e': camAngleX -= 2.0f; break;
        case 'q': camAngleY -= 2.0f; break;
        case 'd': camAngleY += 2.0f; break;
        case 'z': camDistance -= 0.5f; if(camDistance<2) camDistance=2; break;
        case 's': camDistance += 0.5f; break;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Projets1 - Systeme Solaire");

    initScene();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, timerFunc, 0);

    glutMainLoop();
    return 0;
}
