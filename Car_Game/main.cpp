#include <GL/glut.h>
#include <bits/stdc++.h>

using namespace std;

const int WIDTH = 800;
const int HEIGHT = 600;

int playerLane = 1;
int score = 0;

bool gameOver = false;

float enemySpeed = 4.0f;
float roadMove = 0;

struct Enemy
{
    int lane;
    float y;
};

vector<Enemy> enemies;

void drawRect(float x1, float y1,
              float x2, float y2,
              float r, float g, float b)
{
    glColor3f(r, g, b);

    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void drawCircle(float x, float y, float radius,
                float r, float g, float b)
{
    glColor3f(r, g, b);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.1416f / 180;

        glVertex2f(
            x + radius * cos(angle),
            y + radius * sin(angle)
        );
    }

    glEnd();
}

void drawCar(float x, float y,
             float r, float g, float b)
{
    drawRect(x - 22, y - 40,
             x + 22, y + 40,
             r, g, b);

    drawRect(x - 16, y + 10,
             x + 16, y + 28,
             0.5f, 0.85f, 1.0f);

    drawRect(x - 16, y - 28,
             x + 16, y - 12,
             0.3f, 0.7f, 0.9f);

    drawRect(x - 27, y + 20,
             x - 20, y + 32,
             0.05f, 0.05f, 0.05f);

    drawRect(x + 20, y + 20,
             x + 27, y + 32,
             0.05f, 0.05f, 0.05f);

    drawRect(x - 27, y - 32,
             x - 20, y - 20,
             0.05f, 0.05f, 0.05f);

    drawRect(x + 20, y - 32,
             x + 27, y - 20,
             0.05f, 0.05f, 0.05f);

    drawRect(x - 17, y + 34,
             x - 8, y + 40,
             1.0f, 1.0f, 0.2f);

    drawRect(x + 8, y + 34,
             x + 17, y + 40,
             1.0f, 1.0f, 0.2f);
}

void drawRoad()
{
    drawRect(0, 0, WIDTH, HEIGHT,
             0.1f, 0.55f, 0.15f);

    drawRect(200, 0, 600, HEIGHT,
             0.18f, 0.18f, 0.18f);

    drawRect(195, 0, 205, HEIGHT,
             1, 1, 1);

    drawRect(595, 0, 605, HEIGHT,
             1, 1, 1);

    for (float y = -80 + roadMove; y < HEIGHT; y += 80)
    {
        drawRect(328, y, 333, y + 40,
                 1, 1, 1);

        drawRect(466, y, 471, y + 40,
                 1, 1, 1);
    }
}

void drawPlayer()
{
    float laneX[] = {266, 400, 534};

    drawCar(laneX[playerLane], 90,
            0.1f, 0.3f, 1.0f);
}

void drawEnemies()
{
    float laneX[] = {266, 400, 534};

    for (int i = 0; i < enemies.size(); i++)
    {
        drawCar(laneX[enemies[i].lane],
                enemies[i].y,
                0.9f, 0.1f, 0.1f);
    }
}

void createEnemy()
{
    Enemy e;

    e.lane = rand() % 3;
    e.y = HEIGHT + 50;

    enemies.push_back(e);
}

void checkCollision()
{
    for (int i = 0; i < enemies.size(); i++)
    {
        if (playerLane == enemies[i].lane)
        {
            if (enemies[i].y < 145 &&
                enemies[i].y > 35)
            {
                gameOver = true;
            }
        }
    }
}

void update(int value)
{
    if (!gameOver)
    {
        roadMove += 6.0f;

        if (roadMove >= 80)
            roadMove = 0;

        for (int i = 0; i < enemies.size(); i++)
        {
            enemies[i].y -= enemySpeed;
        }

        for (int i = 0; i < enemies.size(); )
        {
            if (enemies[i].y < -60)
            {
                enemies.erase(enemies.begin() + i);
                score += 10;
            }
            else
            {
                i++;
            }
        }

        static int counter = 0;

        counter++;

        if (counter >= 80)
        {
            createEnemy();
            counter = 0;
        }

        if (score > 0 && score % 100 == 0)
        {
            enemySpeed = 4.0f + score / 100.0f * 0.2f;
        }

        checkCollision();
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y)
{
    if (key == 27)
        exit(0);

    if (key == 'a' || key == 'A')
    {
        if (!gameOver && playerLane > 0)
            playerLane--;
    }

    if (key == 'd' || key == 'D')
    {
        if (!gameOver && playerLane < 2)
            playerLane++;
    }

    if (key == 'r' || key == 'R')
    {
        gameOver = false;
        score = 0;
        enemySpeed = 4.0f;
        playerLane = 1;
        roadMove = 0;
        enemies.clear();
    }

    glutPostRedisplay();
}

void specialKeys(int key, int x, int y)
{
    if (gameOver)
        return;

    if (key == GLUT_KEY_LEFT && playerLane > 0)
        playerLane--;

    if (key == GLUT_KEY_RIGHT && playerLane < 2)
        playerLane++;

    glutPostRedisplay();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawRoad();
    drawEnemies();
    drawPlayer();

    stringstream ss;
    ss << "SCORE: " << score;

    glColor3f(1, 1, 1);
    glRasterPos2f(20, 570);

    string s = ss.str();

    for (int i = 0; i < s.length(); i++)
    {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18,
            s[i]
        );
    }

    if (gameOver)
    {
        drawRect(220, 230, 580, 370,
                 0.05f, 0.05f, 0.05f);

        glColor3f(1, 0.1f, 0.1f);
        glRasterPos2f(330, 330);

        string msg = "GAME OVER!";

        for (int i = 0; i < msg.length(); i++)
        {
            glutBitmapCharacter(
                GLUT_BITMAP_HELVETICA_18,
                msg[i]
            );
        }

        glColor3f(1, 1, 1);
        glRasterPos2f(300, 290);

        string restart = "Press R to Restart";

        for (int i = 0; i < restart.length(); i++)
        {
            glutBitmapCharacter(
                GLUT_BITMAP_HELVETICA_18,
                restart[i]
            );
        }
    }

    glutSwapBuffers();
}

void init()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, WIDTH, 0, HEIGHT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glClearColor(0, 0, 0, 1);
}

int main(int argc, char** argv)
{
    srand(time(0));

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(100, 50);

    glutCreateWindow("Three Lane Car Racing Game");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
