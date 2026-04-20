#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <windows.h>

#define MAX_RAINDROPS 100


// Declaring all functions
void display();
void reshape(int w,int h);
void drawSun(float x, float y, float radius);
void drawWave(float x, float y);
void drawBird(float x, float y, float size);
void drawBoat(float x, float y);
void drawCloud(float x, float y);
void drawCircle(float cx, float cy, float r);
void timer(int);
void specialKeys(int key, int x, int y);
void mouse(int button, int state, int x, int y);

// Variables for animation and positions
float step = 0;
float rise = 0;
float boat = 0;
float boatX = -3;
int sunDirection = 1;
float sunAngle = 0;
float sunRayAngle = 0;
int waveDirection = 1;
int boatDirection = 1;

int showClouds = 1;       // 1 = show clouds, 0 = hide clouds
int cloudColorMode = 0;   // 0 = white, 1 = gray
int showSun = 1;          // 1 = show sun, 0 = hide sun


typedef struct {
    float x, y;
} RainDrop;

int raining = 0; // 1 = raining, 0 = not raining
RainDrop rain[MAX_RAINDROPS];


void init() {
    glClearColor(0.71, 0.86, 0.98, 0.0); // Background color

    // Initialize raindrops with random positions
    for(int i = 0; i < MAX_RAINDROPS; i++) {
        rain[i].x = -10 + (rand() % 2000) / 100.0f;
        rain[i].y = 10 + rand() % 10;
    }
}

int main(int argc,char**argv) {
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_RGB);


    // set window position and size
    glutInitWindowPosition(200,0);
    glutInitWindowSize(1200,800);


    glutCreateWindow("221002293 - 221003416");


    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutTimerFunc(0, timer, 0);

    init();
    glutMainLoop();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Draw sun if visible
    if(showSun) {
        glPushMatrix();
            glTranslatef(-6 + rise, -6 + rise, 0); // Sun position
            glRotatef(sunAngle, 0.0, 0.0, 1.0); // Rotate sun
            glTranslatef(-(-6 + rise), -(-6 + rise), 0);

            // Colors of sun
            glColor3f(1.0,0.76,0.39);
            drawSun(-6 + rise,-6 + rise,4);
            glColor3f(1.0,0.69,0.27);
            drawSun(-6 + rise,-6 + rise,3.7);
        glPopMatrix();
    }

    // Draw clouds
    if(showClouds) {
        drawCloud(-6, 6);
        drawCloud(6, 1);
        drawCloud(0, 3);
    }

    // Draw birds
    glColor3f(0.1, 0.1, 0.1);
    glLineWidth(3);
    drawBird(-6, 2, 0.5);
    drawBird(-7, 6, 0.5);
    drawBird(-4, 5, 0.5);
    drawBird(-1, 3, 0.5);
    drawBird(2, 5.5, 0.5);

    // Draw boat
    drawBoat(boatX, -2.5);

    // Draw sea
    glColor3f(0.3,0.5,0.8);
    glBegin(GL_POLYGON);
        glVertex2f(9.99, -4);
        glVertex2f(-9.99, -4);
        glVertex2f(-9.99, -10);
        glVertex2f(9.99, -10);
    glEnd();

    // Draw waves
    glColor3f(0.39,0.67,0.9);
    drawWave(-10 + step, -4.5);
    drawWave(-6 + step, -4.5);
    drawWave(-2 + step, -4.5);
    drawWave(2 + step, -4.5);
    drawWave(6 + step, -4.5);
    drawWave(10 + step, -4.5);

    glColor3f(0.31,0.59,0.82);
    drawWave(-10 + step, -6);
    drawWave(-6 + step, -6);
    drawWave(-2 + step, -6);
    drawWave(2 + step, -6);
    drawWave(6 + step, -6);
    drawWave(10 + step, -6);

    glColor3f(0.24,0.51,0.75);
    drawWave(-10 + step, -7.5);
    drawWave(-6 + step, -7.5);
    drawWave(-2 + step, -7.5);
    drawWave(2 + step, -7.5);
    drawWave(6 + step, -7.5);
    drawWave(10 + step, -7.5);

    glColor3f(0.16,0.43,0.67);
    drawWave(-10 + step, -9);
    drawWave(-6 + step, -9);
    drawWave(-2 + step, -9);
    drawWave(2 + step, -9);
    drawWave(6 + step, -9);
    drawWave(10 + step, -9);

    // Draw rain if raining
    if(raining) {
        glColor3f(1.0, 1.0, 1.0); // white raindrops
        glLineWidth(2);
        glBegin(GL_LINES);
        for(int i = 0; i < MAX_RAINDROPS; i++) {
            glVertex2f(rain[i].x, rain[i].y);
            glVertex2f(rain[i].x, rain[i].y - 0.5);
        }
        glEnd();
    }

    glFlush();
}


void drawBird(float x, float y, float size) {
    glBegin(GL_LINE_STRIP);
        glVertex2f(x - size, y);
        glVertex2f(x, y - size / 2);
        glVertex2f(x + size, y);
    glEnd();
}

void drawCloud(float x, float y) {
    if(cloudColorMode == 0)
        glColor3f(1.0, 1.0, 1.0); // Sunny cloud
    else
        glColor3f(0.5, 0.5, 0.5); // Rainy cloud

    drawCircle(x, y, 1.2);
    drawCircle(x + 1.0, y + 0.2, 1.0);
    drawCircle(x - 1.0, y + 0.2, 1.0);
    drawCircle(x + 0.5, y + 0.6, 0.8);
    drawCircle(x - 0.5, y + 0.6, 0.8);
}

void drawCircle(float cx, float cy, float r) {
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.14159 / 180;
        glVertex2f(cx + cos(angle) * r, cy + sin(angle) * r);
    }
    glEnd();
}

void drawBoat(float x, float y) {

    // Boat base
    glColor3f(0.5, 0.2, 0.1);
    glBegin(GL_POLYGON);
        glVertex2f(x - 2, y + boat);
        glVertex2f(x + 2, y + boat);
        glVertex2f(x + 1.5, y - 1 + boat);
        glVertex2f(x - 1.5, y - 1 + boat);
    glEnd();

    // Boat mast
    glColor3f(0.3, 0.3, 0.3);
    glBegin(GL_LINES);
        glVertex2f(x - 0.5, y + boat);
        glVertex2f(x - 0.5, y + 3 + boat);
    glEnd();

    // Boat sail
    glColor3f(0.95, 0.95, 0.95);
    glBegin(GL_TRIANGLES);
        glVertex2f(x - 0.5, y + 3 + boat);
        glVertex2f(x - 0.5, y + boat);
        glVertex2f(x + 1, y + 1.5 + boat);
    glEnd();
}

void drawSun(float x, float y, float radius) {
    // Draw Circle of sun
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.14159 / 180;
        glVertex2f(x + cos(angle) * radius, y + sin(angle) * radius);
    }
    glEnd();

    // Rotating rays
    glPushMatrix();
    glTranslatef(x, y, 0);
    glRotatef(sunRayAngle, 0, 0, 1);
    glTranslatef(-x, -y, 0);

    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 360; i += 20) {
        float angle = i * 3.14159 / 180;
        float innerX = x + cos(angle) * radius;
        float innerY = y + sin(angle) * radius;
        float outerX = x + cos(angle) * (radius + 1.5);
        float outerY = y + sin(angle) * (radius + 1.5);
        float sideX = x + cos(angle + 0.05) * (radius + 0.5);
        float sideY = y + sin(angle + 0.05) * (radius + 0.5);

        glVertex2f(innerX, innerY);
        glVertex2f(sideX, sideY);
        glVertex2f(outerX, outerY);
    }
    glEnd();

    glPopMatrix();
}

void drawWave(float x, float y) {
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.14 / 180;
        glVertex2f(x + cos(angle) * 2.5, y + sin(angle) * 1.5);
    }
    glEnd();
}

// Timer function for animation
void timer(int) {

    // Animate waves
    step += 0.2 * waveDirection;
    if (step >= 1) waveDirection = -1;
    else if (step <= -1) waveDirection = 1;

    // Animate sun rising
    rise += 0.2 * sunDirection;
    if (rise >= 14) sunDirection = 0;

    // Rotate sun
    sunAngle += 2;
    if (sunAngle >= 360) sunAngle -= 360;

    // Animate boat
    boat += 0.1 * boatDirection;
    if (boat >= 0.1) boatDirection = -1;
    else if (boat <= -0.1) boatDirection = 1;

    // Animate rain
    if(raining) {
        for(int i = 0; i < MAX_RAINDROPS; i++) {
            rain[i].y -= 0.3;
            if(rain[i].y < -10) { // Reset if below screen
                rain[i].y = 10;
                rain[i].x = -10 + (rand() % 2000)/100.0f;
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(5000/4000, timer, 0);
}

// Arrow keys to move boat left/right
void specialKeys(int key, int x, int y) {
    switch(key) {
        case GLUT_KEY_LEFT:
            boatX -= 0.5;
            if(boatX < -8) boatX = -8; // left boundary
            break;
        case GLUT_KEY_RIGHT:
            boatX += 0.5;
            if(boatX > 8) boatX = 8; // right boundary
            break;
    }
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cloudColorMode = 1; // gray clouds
        showSun = 0;        // hide sun
        raining = 1;        // start rain
        glutPostRedisplay();
    }
}

void reshape(int w,int h) {
    glViewport(0,0,(GLsizei)w,(GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10,10,-10,10);
    glMatrixMode(GL_MODELVIEW);
}
