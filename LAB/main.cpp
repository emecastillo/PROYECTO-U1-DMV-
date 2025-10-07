#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <iostream>
#include <fstream>
#include <ctime>

const int WIDTH = 800;
const int HEIGHT = 600;

bool showGrid = true;
bool showAxes = true;
int gridSpacing = 20;
int drawMode = 1;
int color = 1;
int pointSize = 1;

std::vector<std::pair<int, int>> puntos;

void setColor(int c) {
    switch (c) {
        case 1: glColor3f(0, 0, 0); break;
        case 2: glColor3f(1, 0, 0); break;
        case 3: glColor3f(0, 1, 0); break;
        case 4: glColor3f(0, 0, 1); break;
    }
}

void lineaDirecta(int x1, int y1, int x2, int y2) {
    glBegin(GL_POINTS);
    if (x1 == x2) {
        int yStart = std::min(y1, y2);
        int yEnd = std::max(y1, y2);
        for (int y = yStart; y <= yEnd; y++) glVertex2i(x1, y);
    } else {
        float m = float(y2 - y1) / float(x2 - x1);
        float b = y1 - m * x1;
        int xStart = std::min(x1, x2);
        int xEnd = std::max(x1, x2);
        for (int x = xStart; x <= xEnd; x++) {
            int y = round(m * x + b);
            glVertex2i(x, y);
        }
    }
    glEnd();
}

void lineaDDA(int x1, int y1, int x2, int y2) {
    glBegin(GL_POINTS);
    int dx = x2 - x1, dy = y2 - y1;
    int steps = std::max(abs(dx), abs(dy));
    float x = x1, y = y1;
    float incX = dx / float(steps), incY = dy / float(steps);
    for (int i = 0; i <= steps; i++) {
        glVertex2i(round(x), round(y));
        x += incX; y += incY;
    }
    glEnd();
}
void circuloPuntoMedio(int xc, int yc, int r) {
    glBegin(GL_POINTS);
    int x = 0, y = r;
    int p = 1 - r;
    while (x <= y) {
        glVertex2i(xc + x, yc + y);
        glVertex2i(xc - x, yc + y);
        glVertex2i(xc + x, yc - y);
        glVertex2i(xc - x, yc - y);
        glVertex2i(xc + y, yc + x);
        glVertex2i(xc - y, yc + x);
        glVertex2i(xc + y, yc - x);
        glVertex2i(xc - y, yc - x);
        x++;
        if (p < 0)
            p += 2 * x + 1;
        else {
            y--;
            p += 2 * (x - y) + 1;
        }
    }
    glEnd();
}

void elipsePuntoMedio(int xc, int yc, int rx, int ry) {
    glBegin(GL_POINTS);
    int x = 0, y = ry;
    float rx2 = rx * rx, ry2 = ry * ry;
    float p1 = ry2 - rx2 * ry + 0.25 * rx2;
    float dx = 2 * ry2 * x;
    float dy = 2 * rx2 * y;

    while (dx < dy) {
        glVertex2i(xc + x, yc + y); glVertex2i(xc - x, yc + y);
        glVertex2i(xc + x, yc - y); glVertex2i(xc - x, yc - y);
        if (p1 < 0) {
            x++; dx += 2 * ry2;
            p1 += dx + ry2;
        } else {
            x++; y--; dx += 2 * ry2; dy -= 2 * rx2;
            p1 += dx - dy + ry2;
        }
    }

    float p2 = ry2 * (x + 0.5f) * (x + 0.5f) + rx2 * (y - 1) * (y - 1) - rx2 * ry2;
    while (y >= 0) {
        glVertex2i(xc + x, yc + y); glVertex2i(xc - x, yc + y);
        glVertex2i(xc + x, yc - y); glVertex2i(xc - x, yc - y);
        if (p2 > 0) {
            y--; dy -= 2 * rx2;
            p2 += rx2 - dy;
        } else {
            x++; y--; dx += 2 * ry2; dy -= 2 * rx2;
            p2 += dx - dy + rx2;
        }
    }
    glEnd();
}

void drawGrid() {
    if (!showGrid) return;
    glColor3f(0.85, 0.85, 0.85);
    glBegin(GL_LINES);
    for (int x = -WIDTH / 2; x <= WIDTH / 2; x += gridSpacing) {
        glVertex2i(x, -HEIGHT / 2);
        glVertex2i(x, HEIGHT / 2);
    }
    for (int y = -HEIGHT / 2; y <= HEIGHT / 2; y += gridSpacing) {
        glVertex2i(-WIDTH / 2, y);
        glVertex2i(WIDTH / 2, y);
    }
    glEnd();
}

void drawAxes() {
    if (!showAxes) return;
    glColor3f(0.2, 0.2, 0.2);
    glBegin(GL_LINES);
    glVertex2i(-WIDTH / 2, 0); glVertex2i(WIDTH / 2, 0);
    glVertex2i(0, -HEIGHT / 2); glVertex2i(0, HEIGHT / 2);
    glEnd();
}
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawGrid();
    drawAxes();
    glPointSize(pointSize);
    setColor(color);

    if (puntos.size() == 2) {
        int x1 = puntos[0].first, y1 = puntos[0].second;
        int x2 = puntos[1].first, y2 = puntos[1].second;

        switch (drawMode) {
            case 1: lineaDirecta(x1, y1, x2, y2); break;
            case 2: lineaDDA(x1, y1, x2, y2); break;
            case 3: {
                int r = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
                circuloPuntoMedio(x1, y1, r);
                break;
            }
            case 4: {
                int rx = abs(x2 - x1);
                int ry = abs(y2 - y1);
                elipsePuntoMedio(x1, y1, rx, ry);
                break;
            }
        }
    }

    glutSwapBuffers();
}

void exportarImagenPPM() {
    unsigned char* pixels = new unsigned char[3 * WIDTH * HEIGHT];
    glReadPixels(0, 0, WIDTH, HEIGHT, GL_RGB, GL_UNSIGNED_BYTE, pixels);
    std::ofstream file("captura.ppm");
    file << "P3\n" << WIDTH << " " << HEIGHT << "\n255\n";
    for (int y = HEIGHT - 1; y >= 0; y--) {
        for (int x = 0; x < WIDTH; x++) {
            int i = (y * WIDTH + x) * 3;
            file << (int)pixels[i] << " " << (int)pixels[i + 1] << " " << (int)pixels[i + 2] << " ";
        }
        file << "\n";
    }
    delete[] pixels;
    file.close();
    std::cout << "Imagen exportada como captura.ppm\n";
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int mx = x - WIDTH / 2;
        int my = HEIGHT / 2 - y;
        if (puntos.size() < 2)
            puntos.push_back({mx, my});
        else {
            puntos.clear();
            puntos.push_back({mx, my});
        }
        glutPostRedisplay();
    }
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'g': case 'G': showGrid = !showGrid; break;
        case 'e': case 'E': showAxes = !showAxes; break;
        case 'c': case 'C': puntos.clear(); break;
        case 's': case 'S': exportarImagenPPM(); break;
    }
    glutPostRedisplay();
}

void menu(int option) {
    switch (option) {
        case 1: drawMode = 1; break;
        case 2: drawMode = 2; break;
        case 3: drawMode = 3; break;
        case 4: drawMode = 4; break;
        case 5: color = 1; break;
        case 6: color = 2; break;
        case 7: color = 3; break;
        case 8: color = 4; break;
        case 9: pointSize = 1; break;
        case 10: pointSize = 2; break;
        case 11: pointSize = 3; break;
        case 12: pointSize = 5; break;
        case 13: puntos.clear(); break;
    }
    glutPostRedisplay();
}

void createMenu() {
    int submenuDibujo = glutCreateMenu(menu);
    glutAddMenuEntry("Linea (Directo)", 1);
    glutAddMenuEntry("Linea (DDA)", 2);
    glutAddMenuEntry("Circulo (Punto Medio)", 3);
    glutAddMenuEntry("Elipse (Punto Medio)", 4);

    int submenuColor = glutCreateMenu(menu);
    glutAddMenuEntry("Negro", 5);
    glutAddMenuEntry("Rojo", 6);
    glutAddMenuEntry("Verde", 7);
    glutAddMenuEntry("Azul", 8);

    int submenuGrosor = glutCreateMenu(menu);
    glutAddMenuEntry("1 px", 9);
    glutAddMenuEntry("2 px", 10);
    glutAddMenuEntry("3 px", 11);
    glutAddMenuEntry("5 px", 12);

    glutCreateMenu(menu);
    glutAddSubMenu("Dibujo", submenuDibujo);
    glutAddSubMenu("Color", submenuColor);
    glutAddSubMenu("Grosor", submenuGrosor);
    glutAddMenuEntry("Limpiar Lienzo", 13);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

void init() {
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-WIDTH/2, WIDTH/2, -HEIGHT/2, HEIGHT/2);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("CAD 2D - OpenGL + FreeGLUT");
    init();
    createMenu();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}

