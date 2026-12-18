#include <windows.h>
#include <GL/glut.h>
#include <bits/stdc++.h>
#ifndef M_PI
#define M_PI 3.14159265358
#endif
#define C_MAX_DROPS 5000

/*---------------------utils-------------------*/
void line(float x1, float y1, float x2, float y2)
{
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void lineLoopQuad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4)
{
    glBegin(GL_LINE_LOOP);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glVertex2f(x4, y4);
    glEnd();
}

void quad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glVertex2f(x4, y4);
    glEnd();
}

void pentagon(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float x5, float y5)
{
    glBegin(GL_POLYGON);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glVertex2f(x4, y4);
    glVertex2f(x5, y5);
    glEnd();
}

void triangle(float x1, float y1, float x2, float y2, float x3, float y3)
{
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

void circle(float x, float y, float radius, int segments = 100)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; i++)
    {
        float theta = 2.0f * M_PI * float(i) / float(segments);
        float dx = radius * cosf(theta);
        float dy = radius * sinf(theta);
        glVertex2f(x + dx, y + dy);
    }
    glEnd();
}
void drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);
    for (int i = 0; text[i] != '\0'; i++)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}
void c_drawLampGlow(float x, float y, float radius)
{
    glBegin(GL_TRIANGLE_FAN);

    glColor4f(1.0f, 1.0f, 0.6f, 0.60f);
    glVertex2f(x, y);

    int segments = 50;
    for (int i = 0; i <= segments; i++)
    {
        float theta = 2.0f * M_PI * float(i) / float(segments);
        float dx = cosf(theta);
        float dy = sinf(theta);

        glColor4f(1.0f, 1.0f, 0.6f, 0.0f);
        glVertex2f(x + dx * radius, y + dy * radius);
    }

    glEnd();
}
/*------------------Global variables---------------------------------------*/
// rain-
bool  c_rainActive = false;

float c_dropX[C_MAX_DROPS];
float c_dropY[C_MAX_DROPS];
float c_dropSpeed[C_MAX_DROPS];
int   c_dropCount = 0;
// cars
bool  c_carMoving = false;

float c_car5X = 0.0f;
float c_car6X = 0.0f;
float c_car7X = 0.0f;
// plane 1
bool  c_plane1Moving = false;
float c_plane1X = 0.0f;
// plane 4
bool  c_plane4Moving = false;
float c_plane4X = 0.0f;
// day/night
bool c_nightMode = false;
// cloud
bool  c_cloudMoving = true;
float c_cloudX = 0.0f;
// wind (trees only)
bool  c_windActive = false;
float c_windAngle = 0.0f;
float c_windDir = 1.0f;
/*-----------------objects-----------------------*/
/*--------------sky-------------------------*/
void c_sky()
{
    if (c_nightMode)
        glColor3ub(11, 29, 51);
    else
        glColor3ub(191, 227, 246);

    quad(-1, 0.5, -1, 1, 1, 1, 1, 0.5);
}

/*---------------------------clouds---------------------------------*/
void c_setCloudColor()
{
    if (c_nightMode)
        glColor3ub(170, 180, 182);
    else
        glColor3ub(245, 251, 252);
}
void c_cloud_1()
{
    c_setCloudColor();
    circle(-0.94, 0.8, 0.06);
    circle(-0.9, 0.84, 0.06);
    circle(-0.82, 0.86, 0.06);
    circle(-0.74, 0.88, 0.06);
    circle(-0.64, 0.84, 0.06);
    circle(-0.7, 0.8, 0.06);
    circle(-0.78, 0.78, 0.06);
    circle(-0.86, 0.78, 0.06);
}
void c_cloud_2()
{
    c_setCloudColor();
    circle(-0.4, 0.84, 0.06);
    circle(-0.34, 0.9, 0.06);
    circle(-0.26, 0.9, 0.06);
    circle(-0.18, 0.9, 0.06);
    circle(-0.12, 0.86, 0.06);
    circle(-0.18, 0.82, 0.06);
    circle(-0.26, 0.8, 0.06);
    circle(-0.34, 0.8, 0.06);
}
void c_cloud_3()
{
    c_setCloudColor();
    quad(0.34, 0.84, 0.5, 0.84, 0.5, 0.78, 0.34, 0.78);
    circle(0.35, 0.83, 0.05);
    circle(0.42, 0.83, 0.05);
    circle(0.47, 0.83, 0.05);
}
void c_cloud_4()
{
    c_setCloudColor();
    circle(0.64, 0.82, 0.06);
    circle(0.7, 0.88, 0.06);
    circle(0.78, 0.9, 0.06);
    circle(0.87, 0.91, 0.06);
    circle(0.92, 0.84, 0.06);
    circle(0.85, 0.83, 0.06);
    circle(0.78, 0.8, 0.07);
    circle(0.7, 0.78, 0.07);
}
void c_clouds()
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glPushMatrix();
    glTranslatef(c_cloudX, 0.0f, 0.0f);
    c_cloud_1();
    c_cloud_2();
    c_cloud_3();
    c_cloud_4();
    glPopMatrix();
}

/*-------------------- mountains-------------------------------*/
void c_mountain_1()
{
    glColor3ub(126, 143, 136);
    triangle(-0.8, 0.7, -0.6, 0.5, -1, 0.5);
}
void c_mountain_2()
{
    glColor3ub(126, 143, 136);
    triangle(-0.6, 0.5, -0.5, 0.7, -0.4, 0.5);
}
void c_mountain_3()
{
    glColor3ub(126, 143, 136);
    triangle(-0.4, 0.5, -0.1, 0.7, 0.2, 0.5);
}
void c_mountain_4()
{
    glColor3ub(126, 143, 136);
    triangle(0.2, 0.5, 0.35, 0.7, 0.5, 0.5);
}
void c_mountain_5()
{
    glColor3ub(126, 143, 136);
    triangle(0.5, 0.5, 0.8, 0.7, 1, 0.5);
}
void c_mountains()
{
    c_mountain_1();
    c_mountain_2();
    c_mountain_3();
    c_mountain_4();
    c_mountain_5();
}
/*---------------------sun------------------------------------*/
void c_sun()
{
    if (c_nightMode)
        glColor3ub(255, 255, 255);
    else
        glColor3ub(252, 151, 50);

    circle(0.16, 0.63, 0.13);
}

/*------------------------field-----------------------------------*/

void c_field_1()
{
    if (c_nightMode)
        glColor3ub(53, 63, 52);
    else
        glColor3ub(214, 232, 199);

    quad(-1, 0.5, -0.2, 0.5, -0.2, 0.2, -1, 0.2);
}
void c_field_2()
{
    if (c_nightMode)
        glColor3ub(53, 63, 52);
    else
        glColor3ub(214, 232, 199);

    quad(0.2, 0.5, 1, 0.5, 1, 0.2, 0.2, 0.2);
}
void c_field_3()
{
    if (c_nightMode)
        glColor3ub(43, 53, 44);
    else
        glColor3ub(195, 221, 175);

    quad(-1, -0.2, -0.2, -0.2, -0.2, -0.6, -1, -0.6);
}
void c_field_4()
{
    if (c_nightMode)
        glColor3ub(43, 53, 44);
    else
        glColor3ub(195, 221, 175);

    quad(0.2, -0.2, 1, -0.2, 1, -0.6, 0.2, -0.6);
}
void c_field_5()
{
    if (c_nightMode)
        glColor3ub(34, 44, 36);
    else
        glColor3ub(173, 207, 150);

    quad(-1, -0.8, -0.2, -0.8, -0.2, -1, -1, -1);
}
void c_field_6()
{
    if (c_nightMode)
        glColor3ub(34, 44, 36);
    else
        glColor3ub(173, 207, 150);

    quad(0.2, -0.8, 1, -0.8, 1, -1, 0.2, -1);
}
void c_fields()
{
    c_field_1();
    c_field_2();
    c_field_3();
    c_field_4();
    c_field_5();
    c_field_6();
}
/*--------------Mountains-------------------------*/
/*----------------------Lamp Posts----------------------------------*/
/*--------------------------Benches----------------------------------*/
/*-----------------------------Road-----------------------------------*/
void c_road_2()
{
    glColor3ub(58, 60, 65);
    quad(-1, 0.2, 1, 0.2, 1, -0.2, -1, -0.2);
    glColor3ub(242, 239, 234);
    glLineWidth(3);
    line(-0.9, 0, -0.8, 0);
    line(-0.7, 0, -0.6, 0);
    line(-0.5, 0, -0.4, 0);
    line(-0.3, 0, -0.2, 0);
    line(-0.1, 0, 0, 0);
    line(0.1, 0, 0.2, 0);
    line(0.3, 0, 0.4, 0);
    line(0.5, 0, 0.6, 0);
    line(0.7, 0, 0.8, 0);
    line(0.9, 0, 1, 0);
}
void c_road_1()
{
    glColor3ub(58, 60, 65);
    quad(-0.2, 0.5, 0.2, 0.5, 0.2, -0.4, -0.2, -0.4);
    glColor3ub(242, 239, 234);
    glLineWidth(3);
    line(0, 0.4, 0, 0.3);
    line(0, -0.25, 0, -0.35);
}
void c_road_3()
{
    glColor3ub(58, 60, 65);
    quad(-1, -0.6, 1, -0.6, 1, -0.8, -1, -0.8);
    glColor3ub(242, 239, 234);
    glLineWidth(2);
    line(-0.9, -0.7, -0.8, -0.7);
    line(-0.7, -0.7, -0.6, -0.7);
    line(-0.5, -0.7, -0.4, -0.7);
    line(-0.3, -0.7, -0.2, -0.7);
    line(-0.1, -0.7, 0, -0.7);
    line(0.1, -0.7, 0.2, -0.7);
    line(0.3, -0.7, 0.4, -0.7);
    line(0.5, -0.7, 0.6, -0.7);
    line(0.7, -0.7, 0.8, -0.7);
    line(0.9, -0.7, 1, -0.7);
}
void c_road_4()
{
    glColor3ub(58, 60, 65);
    quad(-0.2, -0.8, 0.2, -0.8, 0.2, -1, -0.2, -1);
    glColor3ub(242, 239, 234);
}
void c_roads()
{
    c_road_1();
    c_road_2();
    c_road_3();
    c_road_4();
}
/*----------------------------Planes-----------------------------*/
void c_plane_1()
{
    glColor3ub(235, 238, 240);
    pentagon(-0.25, 0.03, 0.1, 0.06, 0.25, -0.02, 0.1, -0.06, -0.25, -0.03);
    // wings
    glColor3ub(60, 120, 180);
    triangle(-0.098, 0.043, -0.12, 0.1, 0, 0.05143);
    triangle(-0.0988, -0.04298, 0, -0.05143, -0.14, -0.18);
    // glColor3ub(234, 244, 255);
    quad(-0.32, 0.08, -0.25, 0.03, -0.25, 0, -0.28, 0);
    quad(-0.25, 0, -0.28, 0, -0.32, -0.08, -0.25, -0.03);
    quad(-0.29, 0.02, -0.28, 0, -0.29, -0.02, -0.34, 0);
    // windows
    glColor3ub(60, 70, 80);
    // windshield
    quad(0.1202, 0.0492, 0.1394, 0.039, 0.14, -0.02, 0.12, -0.02);
    // windows
    quad(-0.2, 0.01, -0.19, 0.01, -0.19, -0.01, -0.2, -0.01);
    quad(-0.17, 0.01, -0.16, 0.01, -0.16, -0.01, -0.17, -0.01);
    quad(-0.14, 0.01, -0.13, 0.01, -0.13, -0.01, -0.14, -0.01);
    quad(-0.11, 0.01, -0.10, 0.01, -0.10, -0.01, -0.11, -0.01);
    quad(-0.08, 0.01, -0.07, 0.01, -0.07, -0.01, -0.08, -0.01);
    quad(-0.05, 0.01, -0.04, 0.01, -0.04, -0.01, -0.05, -0.01);
    quad(-0.02, 0.01, -0.01, 0.01, -0.01, -0.01, -0.02, -0.01);
    quad(0.01, 0.01, 0.02, 0.01, 0.02, -0.01, 0.01, -0.01);
    quad(0.04, 0.01, 0.05, 0.01, 0.05, -0.01, 0.04, -0.01);
    // wheel
    line(-0.14, -0.04, -0.14, -0.06);
    line(0.1, -0.06, 0.1, -0.08);
    line(-0.16, -0.06, -0.1601, -0.03771);
    glColor3ub(40, 40, 42);
    circle(-0.14, -0.06, 0.007);
    circle(0.1, -0.08, 0.007);
    circle(-0.16, -0.06, 0.007);
}
void c_plane_2()
{
    glColor3ub(170, 35, 45);
    pentagon(0.3, 0.34, 0.36, 0.38, 0.55, 0.35, 0.55, 0.33, 0.36, 0.32);
    // wings
    glColor3ub(120, 20, 30);
    triangle(0.4, 0.322, 0.436, 0.324, 0.455, 0.28);
    triangle(0.48, 0.4, 0.438, 0.368, 0.401, 0.373);
    quad(0.55, 0.35, 0.57, 0.37, 0.56, 0.34, 0.55, 0.34);
    quad(0.55, 0.34, 0.56, 0.34, 0.57, 0.31, 0.55, 0.33);
    quad(0.58, 0.34, 0.563, 0.33, 0.56, 0.34, 0.563, 0.3505);
    // windows
    glColor3ub(255, 255, 255);
    // windshield
    quad(0.36, 0.38, 0.36, 0.34, 0.34, 0.34, 0.34, 0.366);
    // windows
    quad(0.39, 0.35, 0.4, 0.35, 0.4, 0.34, 0.39, 0.34);
    quad(0.42, 0.35, 0.43, 0.35, 0.43, 0.34, 0.42, 0.34);
    quad(0.45, 0.35, 0.46, 0.35, 0.46, 0.34, 0.45, 0.34);
    quad(0.48, 0.35, 0.49, 0.35, 0.49, 0.34, 0.48, 0.34);
    // wheel
    line(0.36, 0.32, 0.36, 0.31);
    line(0.48, 0.318, 0.48, 0.326);
    circle(0.36, 0.31, 0.005);
    circle(0.48, 0.318, 0.005);
}
void c_plane_3()
{
    glColor3ub(165, 162, 152);
    pentagon(0.68, 0.34, 0.76, 0.38, 0.95, 0.35, 0.95, 0.33, 0.76, 0.32);
    // wings
    triangle(0.801, 0.3735, 0.9, 0.42, 0.86, 0.364);
    triangle(0.8, 0.322, 0.858, 0.325, 0.88, 0.26);
    quad(0.95, 0.35, 0.98, 0.38, 0.96, 0.34, 0.95, 0.34);
    quad(0.95, 0.34, 0.96, 0.34, 0.98, 0.3, 0.95, 0.33);
    quad(0.96, 0.34, 0.9668, 0.3536, 0.99, 0.34, 0.965, 0.33);
    // windows
    glColor3ub(255, 255, 255);
    // windshield
    quad(0.76, 0.38, 0.76, 0.34, 0.73, 0.34, 0.73, 0.365);
    // windows
    quad(0.79, 0.35, 0.8, 0.35, 0.8, 0.34, 0.79, 0.34);
    quad(0.82, 0.35, 0.83, 0.35, 0.83, 0.34, 0.82, 0.34);
    quad(0.85, 0.35, 0.86, 0.35, 0.86, 0.34, 0.85, 0.34);
    quad(0.88, 0.35, 0.89, 0.35, 0.89, 0.34, 0.88, 0.34);
    // wheel
    line(0.76, 0.32, 0.76, 0.305);
    line(0.9, 0.312, 0.9, 0.327);
    circle(0.76, 0.305, 0.005);
    circle(0.9, 0.312, 0.005);
}
void c_plane_4()
{
    glColor3ub(245, 210, 80);
    pentagon(0.05, 0.89, 0.08, 0.92, 0.2, 0.9, 0.2, 0.88, 0.08, 0.88);
    // wings
    triangle(0.16, 0.93, 0.1508, 0.9082, 0.11996, 0.91334);
    triangle(0.12, 0.88, 0.15, 0.88, 0.16, 0.85);
    quad(0.2, 0.9, 0.22, 0.92, 0.21, 0.89, 0.2, 0.89);
    quad(0.2, 0.89, 0.21, 0.89, 0.22, 0.86, 0.2, 0.88);
    quad(0.21, 0.89, 0.213, 0.899, 0.23, 0.89, 0.2134, 0.8798);
    // windows
    glColor3ub(255, 255, 255);
    // windshield
    quad(0.08, 0.92, 0.08, 0.89, 0.07, 0.89, 0.07, 0.91);
    // windows
    quad(0.1, 0.9, 0.11, 0.9, 0.11, 0.89, 0.1, 0.89);
    quad(0.12, 0.9, 0.13, 0.9, 0.13, 0.89, 0.12, 0.89);
    quad(0.14, 0.9, 0.15, 0.9, 0.15, 0.89, 0.14, 0.89);
    quad(0.16, 0.9, 0.17, 0.9, 0.17, 0.89, 0.16, 0.89);
}
void c_planes()
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glPushMatrix();
    glTranslatef(c_plane1X, 0.0f, 0.0f);
    c_plane_1();
    glPopMatrix();

    c_plane_2();
    c_plane_3();

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glPushMatrix();
    glTranslatef(c_plane4X, 0.0f, 0.0f);
    c_plane_4();
    glPopMatrix();
}
/*----------------------------terminals-----------------------------*/
void c_terminal_1()
{
    glColor3ub(201, 165, 106);
    quad(-0.85, -0.35, -0.5, -0.35, -0.5, -0.6, -0.85, -0.6);
    // text letter
    glColor3ub(255, 255, 255);
    drawText(-0.74, -0.5, "Terminal-1");
    // windows
    glColor3ub(234, 244, 255);
    quad(-0.82, -0.38, -0.78, -0.38, -0.78, -0.42, -0.82, -0.42);
    quad(-0.74, -0.38, -0.7, -0.38, -0.7, -0.42, -0.74, -0.42);
    quad(-0.66, -0.38, -0.62, -0.38, -0.62, -0.42, -0.66, -0.42);
    quad(-0.58, -0.38, -0.54, -0.38, -0.54, -0.42, -0.58, -0.42);
    // door
    glColor3ub(235, 229, 223);
    quad(-0.75, -0.55, -0.6, -0.55, -0.6, -0.6, -0.75, -0.6);
}
void c_terminal_2()
{
    glColor3ub(201, 165, 106);
    quad(-0.3, -0.35, 0.3, -0.35, 0.3, -0.6, -0.3, -0.6);
    // text letter
    glColor3ub(255, 255, 255);
    drawText(-0.08, -0.5, "Central Terminal");
    // windows
    glColor3ub(234, 244, 255);
    quad(-0.26, -0.38, -0.22, -0.38, -0.22, -0.42, -0.26, -0.42);
    quad(-0.18, -0.38, -0.14, -0.38, -0.14, -0.42, -0.18, -0.42);
    quad(-0.1, -0.38, -0.06, -0.38, -0.06, -0.42, -0.1, -0.42);
    quad(-0.02, -0.38, 0.02, -0.38, 0.02, -0.42, -0.02, -0.42);
    quad(0.06, -0.38, 0.1, -0.38, 0.1, -0.42, 0.06, -0.42);
    quad(0.14, -0.38, 0.18, -0.38, 0.18, -0.42, 0.14, -0.42);
    quad(0.22, -0.38, 0.26, -0.38, 0.26, -0.42, 0.22, -0.42);
    // door
    glColor3ub(235, 229, 223);
    quad(-0.2, -0.55, -0.1, -0.55, -0.1, -0.6, -0.2, -0.6);
    quad(0.1, -0.55, 0.2, -0.55, 0.2, -0.6, 0.1, -0.6);
}
void c_terminal_3()
{
    glColor3ub(201, 165, 106);
    quad(0.5, -0.35, 0.8, -0.35, 0.8, -0.6, 0.5, -0.6);
    // text letter 0.6, -0.5
    glColor3ub(255, 255, 255);
    drawText(0.6, -0.5, "Terminal-2");
    // windows
    glColor3ub(234, 244, 255);
    quad(0.54, -0.38, 0.58, -0.38, 0.58, -0.42, 0.54, -0.42);
    quad(0.62, -0.38, 0.66, -0.38, 0.66, -0.42, 0.62, -0.42);
    quad(0.7, -0.38, 0.74, -0.38, 0.74, -0.42, 0.7, -0.42);
    // door
    glColor3ub(235, 229, 223);
    quad(0.6, -0.55, 0.7, -0.55, 0.7, -0.6, 0.6, -0.6);
}
void c_terminals()
{
    c_terminal_1();
    c_terminal_2();
    c_terminal_3();
}
/*-------------------------control tower--------------------------------*/
void c_control_1()
{
    glColor3ub(75, 167, 177);
    quad(-0.91, 0.41, -0.64, 0.41, -0.64, 0.23, -0.91, 0.23);
    // windows
    glColor3ub(191, 239, 255);
    quad(-0.88, 0.38, -0.84, 0.38, -0.84, 0.34, -0.88, 0.34);
    quad(-0.82, 0.38, -0.78, 0.38, -0.78, 0.34, -0.82, 0.34);
    quad(-0.76, 0.38, -0.72, 0.38, -0.72, 0.34, -0.76, 0.34);
    quad(-0.70, 0.38, -0.66, 0.38, -0.66, 0.34, -0.70, 0.34);
    quad(-0.88, 0.3, -0.84, 0.3, -0.84, 0.26, -0.88, 0.26);
    quad(-0.82, 0.3, -0.78, 0.3, -0.78, 0.26, -0.82, 0.26);
    quad(-0.76, 0.3, -0.72, 0.3, -0.72, 0.26, -0.76, 0.26);
    quad(-0.70, 0.3, -0.66, 0.3, -0.66, 0.26, -0.70, 0.26);
}
void c_control_2()
{
    glColor3ub(75, 167, 177);
    quad(-0.48, 0.3, -0.38, 0.3, -0.38, 0.22, -0.48, 0.22);
    // windows
    glColor3ub(191, 239, 255);
    quad(-0.46, 0.28, -0.44, 0.28, -0.44, 0.26, -0.46, 0.26);
    quad(-0.42, 0.28, -0.4, 0.28, -0.4, 0.26, -0.42, 0.26);
    quad(-0.46, 0.24, -0.44, 0.24, -0.44, 0.22, -0.46, 0.22);
    quad(-0.42, 0.24, -0.4, 0.24, -0.4, 0.22, -0.42, 0.22);
}
void c_control_3()
{
    glColor3ub(75, 167, 177);
    quad(-0.35, 0.35, -0.3, 0.35, -0.3, 0.22, -0.35, 0.22);
    quad(-0.38, 0.42, -0.27, 0.42, -0.25, 0.4, -0.4, 0.4);
    glColor3ub(191, 239, 255);
    quad(-0.4, 0.4, -0.25, 0.4, -0.3, 0.35, -0.35, 0.35);
    quad(-0.35, 0.45, -0.3, 0.45, -0.27, 0.42, -0.38, 0.42);

}
void c_controls()
{
    c_control_1();
    c_control_2();
    c_control_3();
}
/*-----------------------------fences-----------------------------------*/
void c_fence_1()
{
    glColor3ub(139, 58, 58);
    glLineWidth(5);
    // vertical
    line(-0.98, -0.44, -0.98, -0.6);
    line(-0.94, -0.44, -0.94, -0.6);
    line(-0.90, -0.44, -0.90, -0.6);
    // horizontal
    line(-0.99, -0.46, -0.87, -0.46);
    line(-0.99, -0.50, -0.87, -0.50);
    line(-0.99, -0.54, -0.87, -0.54);
    line(-0.99, -0.58, -0.87, -0.58);
}
void c_fence_2()
{
    glColor3ub(139, 58, 58);
    glLineWidth(5);
    // vertical
    line(-0.48, -0.44, -0.48, -0.6);
    line(-0.44, -0.44, -0.44, -0.6);
    line(-0.40, -0.44, -0.40, -0.6);
    line(-0.36, -0.44, -0.36, -0.6);
    line(-0.32, -0.44, -0.32, -0.6);
    // horizontal
    line(-0.49, -0.46, -0.31, -0.46);
    line(-0.49, -0.5, -0.31, -0.5);
    line(-0.49, -0.54, -0.31, -0.54);
    line(-0.49, -0.58, -0.31, -0.58);
}
void c_fence_3()
{
    glColor3ub(139, 58, 58);
    glLineWidth(5);
    // vertical
    line(0.32, -0.44, 0.32, -0.6);
    line(0.36, -0.44, 0.36, -0.6);
    line(0.40, -0.44, 0.40, -0.6);
    line(0.44, -0.44, 0.44, -0.6);
    line(0.48, -0.44, 0.48, -0.6);
    // horizontal
    line(0.31, -0.46, 0.49, -0.46);
    line(0.31, -0.50, 0.49, -0.50);
    line(0.31, -0.54, 0.49, -0.54);
    line(0.31, -0.58, 0.49, -0.58);
}
void c_fence_4()
{
    glColor3ub(139, 58, 58);
    glLineWidth(5);
    // vertical
    line(0.82, -0.44, 0.82, -0.6);
    line(0.86, -0.44, 0.86, -0.6);
    line(0.90, -0.44, 0.90, -0.6);
    line(0.94, -0.44, 0.94, -0.6);
    line(0.98, -0.44, 0.98, -0.6);
    // horizontal
    line(0.81, -0.46, 0.99, -0.46);
    line(0.81, -0.50, 0.99, -0.50);
    line(0.81, -0.54, 0.99, -0.54);
    line(0.81, -0.58, 0.99, -0.58);
}
void c_fences()
{
    c_fence_1();
    c_fence_2();
    c_fence_3();
    c_fence_4();
}
/*-----------------------------trees-----------------------------------*/
void c_tree_1()
{
    glColor3ub(139, 107, 78);
    glLineWidth(6);
    line(-0.8, -0.9, -0.8, -1);
    glColor3ub(47, 174, 100);
    triangle(-0.8, -0.82, -0.74, -0.9, -0.86, -0.9);
    triangle(-0.8, -0.86, -0.73, -0.95, -0.87, -0.95);
}
void c_tree_2()
{
    glColor3ub(139, 107, 78);
    glLineWidth(6);
    line(-0.6, -0.9, -0.6, -1);
    glColor3ub(47, 174, 100);
    triangle(-0.6, -0.82, -0.54, -0.9, -0.66, -0.9);
    triangle(-0.6, -0.86, -0.53, -0.95, -0.67, -0.95);
}
void c_tree_3()
{
    glColor3ub(139, 107, 78);
    glLineWidth(6);
    line(-0.4, -0.9, -0.4, -1);
    glColor3ub(47, 174, 100);
    triangle(-0.4, -0.82, -0.34, -0.9, -0.46, -0.9);
    triangle(-0.4, -0.86, -0.33, -0.95, -0.47, -0.95);
}
void c_tree_4()
{
    glColor3ub(139, 107, 78);
    glLineWidth(6);
    line(0.4, -0.9, 0.4, -1);
    glColor3ub(47, 174, 100);
    triangle(0.4, -0.82, 0.46, -0.9, 0.34, -0.9);
    triangle(0.4, -0.86, 0.47, -0.95, 0.33, -0.95);
}
void c_tree_5()
{
    glColor3ub(139, 107, 78);
    glLineWidth(6);
    line(0.6, -0.9, 0.6, -1);
    glColor3ub(47, 174, 100);
    triangle(0.6, -0.82, 0.66, -0.9, 0.54, -0.9);
    triangle(0.6, -0.86, 0.67, -0.95, 0.53, -0.95);
}
void c_tree_6()
{
    glColor3ub(139, 107, 78);
    glLineWidth(6);
    line(0.8, -0.9, 0.8, -1);
    glColor3ub(47, 174, 100);
    triangle(0.8, -0.82, 0.86, -0.9, 0.74, -0.9);
    triangle(0.8, -0.86, 0.87, -0.95, 0.73, -0.95);
}
void c_trees()
{
    c_tree_1();
    c_tree_2();
    c_tree_3();
    c_tree_4();
    c_tree_5();
    c_tree_6();
}
void c_trees_windy()
{
    float sway = sinf(c_windAngle) * 3.0f;

    // tree 1
    glPushMatrix();
    glTranslatef(-0.8f, -1.0f, 0.0f);
    glRotatef(sway, 0, 0, 1);
    glTranslatef(0.8f, 1.0f, 0.0f);
    c_tree_1();
    glPopMatrix();

    // tree 2
    glPushMatrix();
    glTranslatef(-0.6f, -1.0f, 0.0f);
    glRotatef(sway, 0, 0, 1);
    glTranslatef(0.6f, 1.0f, 0.0f);
    c_tree_2();
    glPopMatrix();

    // tree 3
    glPushMatrix();
    glTranslatef(-0.4f, -1.0f, 0.0f);
    glRotatef(sway, 0, 0, 1);
    glTranslatef(0.4f, 1.0f, 0.0f);
    c_tree_3();
    glPopMatrix();

    // tree 4
    glPushMatrix();
    glTranslatef(0.4f, -1.0f, 0.0f);
    glRotatef(sway, 0, 0, 1);
    glTranslatef(-0.4f, 1.0f, 0.0f);
    c_tree_4();
    glPopMatrix();

    // tree 5
    glPushMatrix();
    glTranslatef(0.6f, -1.0f, 0.0f);
    glRotatef(sway, 0, 0, 1);
    glTranslatef(-0.6f, 1.0f, 0.0f);
    c_tree_5();
    glPopMatrix();

    // tree 6
    glPushMatrix();
    glTranslatef(0.8f, -1.0f, 0.0f);
    glRotatef(sway, 0, 0, 1);
    glTranslatef(-0.8f, 1.0f, 0.0f);
    c_tree_6();
    glPopMatrix();
}
/*---------------------------lamps------------------------------*/
void c_lamp_1()
{
    glColor3ub(252, 151, 50);
    circle(-0.94, -0.4, 0.035);
    if (c_nightMode)
        c_drawLampGlow(-0.94, -0.4, 0.18);
}
void c_lamp_2()
{
    glColor3ub(252, 151, 50);
    circle(-0.4, -0.4, 0.035);
    if (c_nightMode)
        c_drawLampGlow(-0.4, -0.4, 0.18);
}
void c_lamp_3()
{
    glColor3ub(252, 151, 50);
    circle(0.4, -0.4, 0.035);
    if (c_nightMode)
        c_drawLampGlow(0.4, -0.4, 0.18);
}
void c_lamp_4()
{
    glColor3ub(252, 151, 50);
    circle(0.9, -0.4, 0.035);
    if (c_nightMode)
        c_drawLampGlow(0.9, -0.4, 0.18);
}
void c_lamp_5()
{
    glColor3ub(128, 126, 121);
    glLineWidth(3);
    line(-0.95, 0.25, -0.95, 0.45);
    line(-0.95, 0.45, -0.9, 0.45);
    glColor3ub(247, 208, 109);
    triangle(-0.9, 0.45, -0.88, 0.43, -0.92, 0.43);
    glColor3ub(252, 151, 50);
    circle(-0.9, 0.43, 0.01);
    if (c_nightMode)
        c_drawLampGlow(-0.9f, 0.43f, 0.12f);

}
void c_lamp_6()
{
    glColor3ub(128, 126, 121);
    glLineWidth(3);
    line(-0.55, 0.25, -0.55, 0.45);
    line(-0.6, 0.45, -0.5, 0.45);
    glColor3ub(247, 208, 109);
    triangle(-0.6, 0.45, -0.58, 0.42, -0.62, 0.42);
    triangle(-0.5, 0.45, -0.48, 0.42, -0.52, 0.42);
    glColor3ub(252, 151, 50);
    circle(-0.6, 0.42, 0.01);
    circle(-0.5, 0.42, 0.01);
    if (c_nightMode) {
        c_drawLampGlow(-0.6, 0.42, 0.12);
        c_drawLampGlow(-0.5, 0.42, 0.12);
    }

}
void c_lamp_7()
{
    glColor3ub(128, 126, 121);
    glLineWidth(3);
    line(0.25, 0.25, 0.25, 0.45);
    line(0.25, 0.45, 0.3, 0.45);
    glColor3ub(247, 208, 109);
    triangle(0.3, 0.45, 0.32, 0.42, 0.28, 0.42);
    glColor3ub(252, 151, 50);
    circle(0.3, 0.42, 0.01);
    if (c_nightMode)
        c_drawLampGlow(0.3f, 0.42f, 0.12f);

}
void c_lamp_8()
{
    glColor3ub(128, 126, 121);
    glLineWidth(3);
    line(0.65, 0.25, 0.65, 0.45);
    line(0.6, 0.45, 0.7, 0.45);
    glColor3ub(247, 208, 109);
    triangle(0.6, 0.45, 0.62, 0.42, 0.58, 0.42);
    triangle(0.7, 0.45, 0.72, 0.42, 0.68, 0.42);
    glColor3ub(252, 151, 50);
    circle(0.6, 0.42, 0.01);
    circle(0.7, 0.42, 0.01);

    if (c_nightMode) {
        c_drawLampGlow(0.6f, 0.42f, 0.12f);
        c_drawLampGlow(0.7f, 0.42f, 0.12f);
    }

}
void c_lamps()
{
    c_lamp_1();
    c_lamp_2();
    c_lamp_3();
    c_lamp_4();
    c_lamp_5();
    c_lamp_6();
    c_lamp_7();
    c_lamp_8();
}
/*---------------------------cars------------------------------*/
void c_car_1()
{
    glColor3ub(176, 76, 86);
    quad(-0.36, -0.22, -0.28, -0.22, -0.26, -0.26, -0.38, -0.26);
    glColor3ub(139, 31, 43);
    quad(-0.4, -0.26, -0.24, -0.26, -0.24, -0.3, -0.4, -0.3);
    glColor3ub(70, 82, 92);
    // windows
    quad(-0.35, -0.23, -0.33, -0.23, -0.33, -0.25, -0.35, -0.25);
    quad(-0.31, -0.23, -0.29, -0.23, -0.29, -0.25, -0.31, -0.25);
    // wheel
    glColor3ub(35, 35, 38);
    circle(-0.37, -0.3, 0.015);
    circle(-0.28, -0.3, 0.015);
}
void c_car_2()
{
    glColor3ub(211, 140, 222);
    quad(-0.7, -0.26, -0.55, -0.26, -0.55, -0.3, -0.7, -0.3);
    glColor3ub(240, 242, 245);
    quad(-0.62, -0.26, -0.61, -0.22, -0.57, -0.22, -0.55, -0.26);
    // light
    glColor3ub(255, 245, 220);
    quad(-0.595, -0.21, -0.585, -0.21, -0.585, -0.22, -0.595, -0.22);
    glColor3ub(75, 88, 98);
    // windows
    quad(-0.6, -0.23, -0.58, -0.23, -0.58, -0.25, -0.6, -0.25);
    // wheel
    glColor3ub(40, 40, 44);
    circle(-0.67, -0.3, 0.015);
    circle(-0.59, -0.3, 0.015);
}
void c_car_3()
{
    glColor3ub(70, 130, 190);
    quad(0.3, -0.27, 0.4, -0.27, 0.4, -0.3, 0.3, -0.3);
    glColor3ub(120, 175, 225);
    quad(0.33, -0.24, 0.37, -0.24, 0.38, -0.27, 0.32, -0.27);
    glColor3ub(105, 125, 140);
    // windows
    quad(0.335, -0.25, 0.345, -0.25, 0.345, -0.26, 0.335, -0.26);
    quad(0.355, -0.25, 0.365, -0.25, 0.365, -0.26, 0.355, -0.26);
    // wheel
    glColor3ub(45, 45, 48);
    circle(0.32, -0.3, 0.015);
    circle(0.38, -0.3, 0.015);
}
void c_car_4()
{
    glColor3ub(170, 175, 182);
    quad(0.46, -0.27, 0.58, -0.27, 0.58, -0.3, 0.46, -0.3);
    glColor3ub(140, 145, 152);
    quad(0.46, -0.27, 0.49, -0.24, 0.52, -0.24, 0.52, -0.27);
    glColor3ub(70, 82, 92);
    // windows
    quad(0.485, -0.25, 0.5, -0.25, 0.5, -0.26, 0.485, -0.26);
    // wheel
    glColor3ub(30, 30, 32);
    circle(0.49, -0.3, 0.015);
    circle(0.55, -0.3, 0.015);
}
void c_car_5()
{
    glColor3ub(224, 179, 37);
    quad(-0.82, -0.72, -0.68, -0.72, -0.68, -0.76, -0.82, -0.76);
    glColor3ub(241, 205, 92);
    quad(-0.78, -0.68, -0.72, -0.68, -0.7, -0.72, -0.8, -0.72);
    glColor3ub(72, 86, 96);
    // window
    quad(-0.77, -0.69, -0.74, -0.69, -0.74, -0.71, -0.77, -0.71);
    // wheel
    glColor3ub(35, 35, 38);
    circle(-0.79, -0.76, 0.02);
    circle(-0.71, -0.76, 0.02);
}
void c_car_6()
{
    glColor3ub(135, 140, 145);
    quad(-0.02, -0.72, 0.1, -0.72, 0.1, -0.76, -0.02, -0.76);
    glColor3ub(190, 195, 200);
    quad(0.02, -0.68, 0.06, -0.68, 0.08, -0.72, 0, -0.72);
    glColor3ub(120, 135, 145);
    // window
    quad(0.03, -0.69, 0.05, -0.69, 0.05, -0.71, 0.03, -0.71);
    // wheel
    glColor3ub(45, 45, 48);
    circle(0, -0.76, 0.02);
    circle(0.08, -0.76, 0.02);
}
void c_car_7()
{
    glColor3ub(75, 125, 90);
    quad(0.58, -0.72, 0.72, -0.72, 0.72, -0.76, 0.58, -0.76);
    glColor3ub(130, 175, 145);
    quad(0.62, -0.68, 0.68, -0.68, 0.7, -0.72, 0.6, -0.72);
    glColor3ub(110, 125, 135);
    // window
    quad(0.63, -0.69, 0.67, -0.69, 0.67, -0.71, 0.63, -0.71);
    // wheel
    glColor3ub(35, 35, 38);
    circle(0.61, -0.76, 0.02);
    circle(0.69, -0.76, 0.02);
}
void c_moving_cars()
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Car 5
    glPushMatrix();
    glTranslatef(c_car5X, 1.2f, 0.1f);
    c_car_5();
    glPopMatrix();

    // Car 6
    glPushMatrix();
    glTranslatef(c_car6X, 0.0f, 0.0f);
    c_car_6();
    glPopMatrix();

    // Car 7
    glPushMatrix();
    glTranslatef(c_car7X, 0.0f, 0.0f);
    c_car_7();
    glPopMatrix();
}
void c_cars()
{
    c_car_1();
    c_car_2();
    c_car_3();
    c_car_4();
    c_moving_cars();
}
// c_no_entry
void c_no_entry()
{
    glColor3ub(255, 255, 255);
    quad(-0.06, -0.88, 0.06, -0.88, 0.06, -0.94, -0.06, -0.94);
    glColor3ub(255, 0, 0);
    drawText(-0.05, -0.92, "No Entry!");
    glLineWidth(4);
    line(-0.2, -0.88, 0.2, -0.88);
    line(-0.2, -0.94, 0.2, -0.94);
    line(-0.16, -0.88, -0.1, -0.94);
    line(-0.16, -0.94, -0.1, -0.88);
    line(0.1, -0.88, 0.16, -0.94);
    line(0.1, -0.94, 0.16, -0.88);
}
// c_rain
void c_drawRain()
{
    if (!c_rainActive) return;

    glColor3ub(190, 210, 225);
    for (int i = 0; i < c_dropCount; i++)
    {
        glBegin(GL_LINES);
        glVertex2f(c_dropX[i], c_dropY[i]);
        glVertex2f(c_dropX[i], c_dropY[i] - 0.05f);
        glEnd();
    }
}
/*---------------------------c_animations------------------------------*/
// car
void c_car_anim(int val)
{
    if (c_carMoving)
    {
        c_car5X -= 0.004f;
        c_car6X -= 0.006f;
        c_car7X -= 0.005f;

        // reset when fully off screen (tweak if needed)
        if (c_car5X < 2.0f)
            c_car5X = -2.0f;
        if (c_car6X < -2.0f)
            c_car6X = 2.0f;
        if (c_car7X < -2.0f)
            c_car7X = 2.0f;

        glutPostRedisplay();
    }
    glutTimerFunc(20, c_car_anim, 0);
}
// plane - 1
void c_plane1_anim(int val)
{
    if (c_plane1Moving)
    {
        c_plane1X += 0.005f;

        if (c_plane1X > 2.0f)
            c_plane1X = -2.0f;

        glutPostRedisplay();
    }
    glutTimerFunc(20, c_plane1_anim, 0);
}
// plane 4
void c_plane4_anim(int val)
{
    if (c_plane4Moving)
    {
        c_plane4X -= 0.006f;

        if (c_plane4X < -2.0f)
            c_plane4X = 2.0f;

        glutPostRedisplay();
    }
    glutTimerFunc(20, c_plane4_anim, 0);
}
// cloud
void c_cloud_anim(int val)
{
    if (c_cloudMoving)
    {
        c_cloudX += 0.002f;

        if (c_cloudX > 2.0f) c_cloudX = -2.0f;

        glutPostRedisplay();
    }
    glutTimerFunc(20, c_cloud_anim, 0);
}
// wind
void c_wind_anim(int val)
{
    if (c_windActive)
    {
        c_windAngle += 0.08f;
        if (c_windAngle > 1000.0f) c_windAngle = 0.0f;

        glutPostRedisplay();
    }
    glutTimerFunc(16, c_wind_anim, 0);
}
// rain
void c_rainUpdate(int value)
{
    if (c_rainActive)
    {
        if (c_dropCount < C_MAX_DROPS && (rand() % 2) == 0)
        {
            c_dropX[c_dropCount] = (rand() % 2000 / 1000.0f) - 1.0f;
            c_dropY[c_dropCount] = 1.2f;
            c_dropSpeed[c_dropCount] = 0.01f + (rand() % 100 / 10000.0f);
            c_dropCount++;
        }

        for (int i = 0; i < c_dropCount; )
        {
            c_dropY[i] -= c_dropSpeed[i];

            if (c_dropY[i] < -1.2f)
            {
                c_dropX[i] = c_dropX[c_dropCount - 1];
                c_dropY[i] = c_dropY[c_dropCount - 1];
                c_dropSpeed[i] = c_dropSpeed[c_dropCount - 1];
                c_dropCount--;
            }
            else
            {
                i++;
            }
        }

        glutPostRedisplay();
    }

    glutTimerFunc(16, c_rainUpdate, 0);
}
/*------------------------a_events------------------------------------*/
void c_key_events(unsigned char key, int x, int y)
{
    if (key == 'c' || key == 'C')
    {
        c_carMoving = !c_carMoving;
    }
    if (key == 'p' || key == 'P')
    {
        c_plane1Moving = !c_plane1Moving;
    }
    if (key == 'l' || key == 'L')
    {
        c_plane4Moving = !c_plane4Moving;
    }
    if (key == 'm' || key == 'M')
    {
        c_cloudMoving = !c_cloudMoving;
    }
    if (key == 'w' || key == 'W')
    {
        c_windActive = !c_windActive;
    }

}
void c_mouse_event(int button, int state, int x, int y)
{
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_UP)
    {
        c_rainActive = !c_rainActive;
        glutPostRedisplay();
    }
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        c_nightMode = !c_nightMode;
        glutPostRedisplay();
    }
}
/*----------------------------main-----------------------------------------*/
// display
void c_display() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    c_sky();
    c_clouds();
    c_sun();
    c_mountains();
    c_fields();
    c_roads();
    c_planes();
    c_terminals();
    c_controls();
    c_fences();
    if (c_windActive)
        c_trees_windy();
    else
        c_trees();

    c_lamps();
    c_cars();
    c_no_entry();
    c_drawRain();
    glFlush();
}
// main
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(820, 620);
    glutInitWindowPosition(50, 50);
    glutCreateWindow("Scene Three");
    gluOrtho2D(-1, 1, -1, 1);
    // scene
    glutDisplayFunc(c_display);
    // events
    glutMouseFunc(c_mouse_event);
    glutKeyboardFunc(c_key_events);
    // timer
    glutTimerFunc(20, c_cloud_anim, 0);
    glutTimerFunc(20, c_plane1_anim, 0);
    glutTimerFunc(20, c_car_anim, 0);
    glutTimerFunc(20, c_plane4_anim, 0);
    glutTimerFunc(0, c_wind_anim, 0);
    glutTimerFunc(0, c_rainUpdate, 0);
    srand((unsigned)time(0));
    // for lamps
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutMainLoop();
    return 0;
}
