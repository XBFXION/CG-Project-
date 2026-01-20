#ifdef _WIN32
#include <windows.h>
#endif

#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <string>

//  GLOBAL
int winW = 800, winH = 600;
int currentSeason = 0; // 0=Spring, 1=Summer(Rain), 2=Autumn, 3=Winter(Snow)

// Kid
float kidX = -50.0f;
float kidSpeed = 0.5f;
float kidMinX = -100.0f;
float kidMaxX = 180.0f;

// Clouds
float cloudX[4] = {-350, -150, 50, 250};
float cloudSpeed = 0.3f;

// Day-Night
float sunY = 240.0f;
float moonY = -100.0f;
bool isNight = false;
float lightFactor = 1.0f;

// Rain & Snow
float rainY[120];
float snowY[120];
float snowLevel = 0.0f;

// Left-click speed control
int leftClickCount = 0; // 0=1st click, 1=2nd click, 2=3rd click, 3=4th click(reset)

// - BASIC SHAPES
void drawRect(float x,float y,float w,float h){
    glBegin(GL_QUADS);
    glVertex2f(x,y);
    glVertex2f(x+w,y);
    glVertex2f(x+w,y+h);
    glVertex2f(x,y+h);
    glEnd();
}

void drawTriangle(float x1,float y1,float x2,float y2,float x3,float y3){
    glBegin(GL_TRIANGLES);
    glVertex2f(x1,y1);
    glVertex2f(x2,y2);
    glVertex2f(x3,y3);
    glEnd();
}

void drawCircle(float cx,float cy,float r,int seg=40){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0;i<=seg;i++){
        float a = 2*M_PI*i/seg;
        glVertex2f(cx+cos(a)*r, cy+sin(a)*r);
    }
    glEnd();
}

//  OBJECTS
void drawSun(){
    if(!isNight && currentSeason!=3){
        glColor3f(1,1,0);
        drawCircle(-350,sunY,30);
    }
}

void drawMoon(){
    if(isNight){
        glColor3f(0.9f,0.9f,1.0f);
        drawCircle(-350,moonY,25);
    }
}

void drawCloud(float x,float y){
    glColor3f(1,1,1);
    drawCircle(x,y,18);
    drawCircle(x+18,y+10,22);
    drawCircle(x+36,y,18);
}

void drawTree(float x,float y){
    glColor3f(0.55f,0.27f,0.07f);
    drawRect(x,y,20,60);

    if(currentSeason==3) return;

    if(currentSeason==0) glColor3f(0.3f,0.8f,0.3f);
    else if(currentSeason==1) glColor3f(0.0f,0.6f,0.2f);
    else glColor3f(0.8f,0.4f,0.1f);

    drawCircle(x+10,y+70,30);
    drawCircle(x-10,y+60,25);
    drawCircle(x+30,y+60,25);
}

void drawBench(float x,float y){
    glColor3f(0.6f,0.3f,0.1f);
    drawRect(x,y,80,10);
    drawRect(x,y+10,80,10);
    drawRect(x+5,y-20,5,20);
    drawRect(x+70,y-20,5,20);
}

void drawSlide(float x,float y){
    glColor3f(0.3f,0.3f,0.8f);
    drawTriangle(x,y,x+80,y+60,x+80,y);
    glColor3f(0.6f,0.6f,0.6f);
    drawRect(x+75,y,5,60);
    drawRect(x+85,y,5,60);
}

// KID + BALL + UMBRELLA
void drawKid(float x,float y){
    // Head
    glColor3f(1.0f,0.8f,0.6f);
    drawCircle(x,y+10,6);

    // Raincoat
    if(currentSeason==1){
        glColor3f(0.1f,0.1f,0.5f);
        drawRect(x-6,y-12,12,18);
    }
    // ❄️ HEAVY WINTER DRESS
    else if(currentSeason==3){
        glColor3f(0.6f,0.1f,0.1f);
        drawRect(x-8,y-14,16,24);
    }
    // Normal dress
    else{
        glColor3f(0.2f,0.2f,1.0f);
        drawRect(x-2,y-10,4,15);
    }

    // Legs
    glColor3f(0.1f,0.1f,0.1f);
    drawRect(x-6,y-22,3,10);
    drawRect(x+3,y-22,3,10);

    // Arms
    drawRect(x-10,y,10,2);
    drawRect(x,y,10,2);

    // Ball
    glColor3f(1.0f,0.5f,0.0f);
    drawCircle(x+14,y-2,4);

    //  Umbrella only when raining
    if(currentSeason==1){
        glColor3f(0.8f,0.0f,0.0f);
        drawTriangle(x-25,y+25,x+25,y+25,x,y+45);

        glColor3f(0.2f,0.2f,0.2f);
        drawRect(x-1,y+10,2,15);
    }
}

void drawHouse(float x,float y){
    glColor3f(0.9f,0.6f,0.4f);
    drawRect(x,y,100,70);
    glColor3f(0.7f,0.2f,0.2f);
    drawTriangle(x-10,y+70,x+50,y+120,x+110,y+70);
    glColor3f(0.4f,0.2f,0.1f);
    drawRect(x+40,y,20,35);
}

void drawBasketballHoop(float x,float y){
    glColor3f(0.2f,0.2f,0.2f);
    drawRect(x-5,y-80,10,80);
    glColor3f(0.9f,0.9f,0.9f);
    drawRect(x-20,y,40,5);
    glColor3f(1.0f,0.3f,0.0f);
    drawCircle(x,y-5,7);
}

//  WEATHER
void drawRain(){
    glColor3f(0.6f,0.6f,1.0f);
    for(int i=0;i<120;i++){
        glBegin(GL_LINES);
        glVertex2f(-400+i*7,rainY[i]);
        glVertex2f(-400+i*7,rainY[i]-12);
        glEnd();
    }
}

void drawSnow(){
    glColor3f(1,1,1);
    for(int i=0;i<120;i++)
        drawCircle(-400+i*7,snowY[i],2);
}

//  ENVIRONMENT
void drawGround(){
    if(currentSeason==0) glColor3f(0.3f,0.9f,0.3f);
    else if(currentSeason==1) glColor3f(0.1f,0.7f,0.1f);
    else if(currentSeason==2) glColor3f(0.8f,0.5f,0.2f);
    else glColor3f(1,1,1);
    drawRect(-400,-300,800,150);
}

void drawSnowGround(){
    if(currentSeason==3 && snowLevel>0){
        glColor3f(1,1,1);
        drawRect(-400,-300,800,snowLevel);
    }
}

void drawSky(){
    if(isNight)
        glColor3f(0.05f,0.05f,0.2f);
    else
        glColor3f(0.6f*lightFactor,0.9f*lightFactor,1.0f*lightFactor);
    drawRect(-400,-150,800,450);
}

// DISPLAY
void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawSun();
    drawMoon();

    for(int i=0;i<4;i++)
        drawCloud(cloudX[i],200);

    drawGround();
    drawSnowGround();

    drawHouse(260,-150);
    drawTree(-320,-150);
    drawTree(-170,-150);
    drawTree(120,-150);

    drawBench(-40,-150);
    drawSlide(40,-150);
    drawKid(kidX,-150);

    drawBasketballHoop(-330,-90);
    drawBasketballHoop(330,-90);

    if(currentSeason==1) drawRain();
    if(currentSeason==3) drawSnow();

    glutSwapBuffers();
}

//  UPDATE
void update(){
    for(int i=0;i<4;i++){
        cloudX[i]+=cloudSpeed;
        if(cloudX[i]>420) cloudX[i]=-420;
    }

    kidX+=kidSpeed;
    if(kidX>kidMaxX || kidX<kidMinX)
        kidSpeed=-kidSpeed;

    for(int i=0;i<120;i++){
        rainY[i]-=3;
        snowY[i]-=0.6f;
        if(rainY[i]<-300) rainY[i]=300;
        if(snowY[i]<-300) snowY[i]=300;
    }

    if(currentSeason==3 && snowLevel<40) snowLevel+=0.02f;
    if(currentSeason!=3) snowLevel=0;

    if(!isNight){
        sunY-=0.4f;
        lightFactor-=0.0005f;
        if(sunY<=120){
            isNight=true;
            moonY=sunY;
        }
    }else{
        moonY+=0.5f;
        lightFactor+=0.0005f;
        if(moonY>=240){
            isNight=false;
            sunY=240;
        }
    }

    glutPostRedisplay();
}

// INPUT
void mouse(int button,int state,int,int){
    if(state != GLUT_DOWN) return;

    if(button==GLUT_RIGHT_BUTTON){
        currentSeason=(currentSeason+1)%4;
    }
    else if(button==GLUT_LEFT_BUTTON){
        leftClickCount = (leftClickCount + 1) % 4;

        switch(leftClickCount){
            case 0: // 4th click → reset
            case 1: // 1st click
                kidSpeed = 0.5f;
                cloudSpeed = 0.3f;
                break;
            case 2: // 2nd click
                kidSpeed = 1.0f;
                cloudSpeed = 0.6f;
                break;
            case 3: // 3rd click
                kidSpeed = 1.5f;
                cloudSpeed = 0.9f;
                break;
        }
    }
}

//  RESHAPE
void reshape(int w,int h){
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-400,400,-300,300);
    glMatrixMode(GL_MODELVIEW);
}

//  MAIN Function
int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(winW,winH);
    glutCreateWindow("2D Park - Full Scene");

    for(int i=0;i<120;i++){
        rainY[i]=rand()%600;
        snowY[i]=rand()%600;
    }

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutIdleFunc(update);

    glutMainLoop();
    return 0;
}
