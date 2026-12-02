#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

const double PI = 3.14159265358979;
const float TOTAL = 15.0;        // movie koto second cholbe
const int HORIZON = 205;         // aakash ar mati-r shimana (y)

int startTime = 0;               // movie kokhon shuru hoyeche
float timeSec = 0;               // movie-r ekhon-er somoy (second)
float bright = 1;                // 1 = din, 0.35 = raat
float nightAmt = 0;              // 0 = din, 1 = purapuri raat
float skyTop[3], skyBot[3];      // aakasher upor ar niche-r color

// Somoy onujayi aakash ar alo: bhor, din, shondha, raat
float kt[5]       = {0, 4, 10, 12.5, 15};
float kTop[5][3]  = {{0.15, 0.2, 0.45}, {0.3, 0.65, 1.0}, {0.3, 0.65, 1.0}, {0.35, 0.25, 0.5}, {0.03, 0.04, 0.15}};
float kBot[5][3]  = {{1.0, 0.6, 0.35}, {0.75, 0.9, 1.0}, {0.75, 0.9, 1.0}, {1.0, 0.5, 0.25}, {0.15, 0.12, 0.3}};
float kBright[5]  = {0.75, 1.0, 1.0, 0.8, 0.35};

float mixValue(float a, float b, float u)
{
    return a + (b - a) * u;
}

float clamp01(float v)
{
    if (v < 0) return 0;
    if (v > 1) return 1;
    return v;
}

void computeDay()
{
    int i = 0;
    while (i < 3 && timeSec > kt[i + 1])
        i++;
    float u = clamp01((timeSec - kt[i]) / (kt[i + 1] - kt[i]));

    for (int c = 0; c < 3; c++)
    {
        skyTop[c] = mixValue(kTop[i][c], kTop[i + 1][c], u);
        skyBot[c] = mixValue(kBot[i][c], kBot[i + 1][c], u);
    }
    bright = mixValue(kBright[i], kBright[i + 1], u);
    nightAmt = clamp01((0.6f - bright) / 0.25f);
}

// alo onujayi color dim kore
void setColor(float r, float g, float b)
{
    glColor3f(r * bright, g * bright, b * bright);
}

// ---------- Basic shape ----------
void drawPolygon(float x[], float y[], int n)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < n; i++)
        glVertex2f(x[i], y[i]);
    glEnd();
}

void drawRect(float xa, float ya, float xb, float yb)
{
    glBegin(GL_QUADS);
    glVertex2f(xa, ya);
    glVertex2f(xb, ya);
    glVertex2f(xb, yb);
    glVertex2f(xa, yb);
    glEnd();
}

void drawTri(float xa, float ya, float xb, float yb, float xc, float yc)
{
    glBegin(GL_TRIANGLES);
    glVertex2f(xa, ya);
    glVertex2f(xb, yb);
    glVertex2f(xc, yc);
    glEnd();
}

void drawEllipse(float cx, float cy, float rx, float ry)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < 36; i++)
    {
        double a = 2 * PI * i / 36;
        glVertex2f(cx + rx * cos(a), cy + ry * sin(a));
    }
    glEnd();
}

// Translation: x' = x + dx, y' = y + dy
void drawTranslated(float px[], float py[], int n, float dx, float dy)
{
    float x[4], y[4];
    for (int i = 0; i < n; i++)
    {
        x[i] = px[i] + dx;
        y[i] = py[i] + dy;
    }
    drawPolygon(x, y, n);
}

// ---------- Midpoint Circle (bhora) ----------
// Prottek row-er ordhek chowra ber kore, prottek row ekbar-i anke
void fillCircle(int xc, int yc, int r)
{
    int hw[200];
    for (int i = 0; i <= r; i++)
        hw[i] = 0;

    int x = 0;
    int y = r;
    int p = 1 - r;

    hw[y] = max(hw[y], x);
    hw[x] = max(hw[x], y);
    while (x < y)
    {
        x++;
        if (p < 0)
            p += 2 * x + 1;
        else
        {
            y--;
            p += 2 * (x - y) + 1;
        }
        hw[y] = max(hw[y], x);
        hw[x] = max(hw[x], y);
    }

    glBegin(GL_LINES);
    for (int k = -r; k <= r; k++)
    {
        int w = hw[abs(k)];
        glVertex2f(xc - w, yc + k + 0.5f);
        glVertex2f(xc + w + 1, yc + k + 0.5f);
    }
    glEnd();
}

// ---------- Bresenham Line (0 <= m <= 1) ----------
void bresenhamLine(int xs, int ys, int xe, int ye)
{
    int dx = xe - xs;
    int dy = ye - ys;
    int p = 2 * dy - dx;
    int x = xs;
    int y = ys;

    glBegin(GL_POINTS);
    glVertex2i(x, y);
    for (int k = 0; k < dx; k++)
    {
        if (p < 0)
        {
            x = x + 1;
            p = p + 2 * dy;
        }
        else
        {
            x = x + 1;
            y = y + 1;
            p = p + 2 * dy - 2 * dx;
        }
        glVertex2i(x, y);
    }
    glEnd();
}

// ---------- Text ----------
void drawText(const char* text, float x, float y, void* font)
{
    glRasterPos2f(x, y);
    for (int i = 0; text[i] != '\0'; i++)
        glutBitmapCharacter(font, text[i]);
}

// majhkhane, chhaya shoho
void centerText(const char* text, float y, void* font, float a)
{
    float w = glutBitmapLength(font, (const unsigned char*)text);
    float x = 400 - w / 2;
    glColor4f(0, 0, 0, a * 0.7f);
    drawText(text, x + 2, y - 2, font);
    glColor4f(1, 1, 1, a);
    drawText(text, x, y, font);
}

// ================= Scene =================

void drawSky()
{
    glBegin(GL_QUADS);
    glColor3f(skyBot[0], skyBot[1], skyBot[2]);
    glVertex2f(0, HORIZON);
    glVertex2f(800, HORIZON);
    glColor3f(skyTop[0], skyTop[1], skyTop[2]);
    glVertex2f(800, 600);
    glVertex2f(0, 600);
    glEnd();
}

void stars()
{
    if (nightAmt <= 0)
        return;

    int sx[10] = {50, 130, 230, 330, 420, 510, 600, 690, 750, 280};
    int sy[10] = {540, 470, 570, 510, 560, 440, 520, 580, 470, 420};

    glPointSize(3.0);
    glBegin(GL_POINTS);
    for (int i = 0; i < 10; i++)
    {
        float tw = 0.6f + 0.4f * sin(timeSec * 4 + i);
        glColor4f(1, 1, 1, nightAmt * tw);
        glVertex2i(sx[i], sy[i]);
    }
    glEnd();
    glPointSize(2.0);
}

void moon()
{
    if (timeSec < 11.5f)
        return;

    float a = clamp01((timeSec - 11.5f) / 2.0f);
    int my = (int)(330 + (timeSec - 11.5f) * 22);

    glColor4f(1.0f, 1.0f, 0.85f, a * 0.2f);
    fillCircle(600, my, 46);                     // halka glow
    glColor4f(0.97f, 0.97f, 0.88f, a);
    fillCircle(600, my, 26);
}

// Sun: bhor-e bam theke uthe, shondhay dane nambe (translation)
void sun()
{
    float sunX = 60 + (timeSec / 13.0f) * 680;
    float sunY = HORIZON - 15 + 330 * sin(PI * timeSec / 13.0);
    float h = clamp01((sunY - HORIZON) / 300);

    glColor4f(1.0f, 0.75f, 0.3f, 0.25f);
    fillCircle((int)sunX, (int)sunY, 58);        // glow

    glColor3f(1.0f, 0.55f + 0.35f * h, 0.15f + 0.15f * h);
    fillCircle((int)sunX, (int)sunY, 38);
}

void cloud(float cx, float cy, float s)
{
    setColor(1.0f, 1.0f, 1.0f);
    fillCircle((int)cx, (int)cy, (int)(26 * s));
    fillCircle((int)(cx + 30 * s), (int)(cy + 8 * s), (int)(32 * s));
    fillCircle((int)(cx + 64 * s), (int)cy, (int)(26 * s));
}

void clouds()
{
    cloud(40 + timeSec * 25, 520, 1.0f);
    cloud(300 + timeSec * 15, 470, 0.8f);
    cloud(-120 + timeSec * 30, 400, 0.7f);
}

// Pakhi: dana jhapta-jhapti kore (flapping) ar dane ure jay
void bird(float bx, float by, float phase)
{
    float flap = 10 * sin(timeSec * 9 + phase);
    glBegin(GL_LINES);
    glVertex2f(bx - 14, by + flap);
    glVertex2f(bx, by);
    glVertex2f(bx, by);
    glVertex2f(bx + 14, by + flap);
    glEnd();
}

void birds()
{
    glColor3f(0.1f, 0.1f, 0.15f);
    glLineWidth(2.0);
    for (int i = 0; i < 4; i++)
        bird(-60 + timeSec * 52 + i * 38,
             430 + 25 * sin(i * 1.5) + 10 * sin(timeSec * 2 + i), i);
    glLineWidth(1.0);
}

// Dure-r gacher shaari
void farTrees()
{
    setColor(0.12f, 0.4f, 0.15f);
    for (int x = 0; x <= 800; x += 45)
        fillCircle(x, HORIZON + 4, 20 + (x * 7) % 12);
}

void ground()
{
    glBegin(GL_QUADS);
    setColor(0.45f, 0.75f, 0.25f);
    glVertex2f(0, HORIZON);
    glVertex2f(800, HORIZON);
    setColor(0.2f, 0.5f, 0.12f);
    glVertex2f(800, 0);
    glVertex2f(0, 0);
    glEnd();
}

// Pukur: aakasher color-er protibimbo dey
void pond()
{
    setColor(0.3f, 0.45f, 0.2f);
    drawEllipse(190, 110, 158, 50);

    float r = 0.5f * skyBot[0] + 0.5f * 0.12f * bright;
    float g = 0.5f * skyBot[1] + 0.5f * 0.40f * bright;
    float b = 0.5f * skyBot[2] + 0.5f * 0.60f * bright;
    glColor3f(r, g, b);
    drawEllipse(190, 110, 150, 43);

    // jhilmil korano dheu
    glColor3f(r + 0.15f, g + 0.15f, b + 0.12f);
    glBegin(GL_LINES);
    for (int i = 0; i < 4; i++)
    {
        float wx = 90 + i * 55 + 8 * sin(timeSec * 3 + i);
        float wy = 85 + (i % 2) * 40;
        glVertex2f(wx, wy);
        glVertex2f(wx + 24, wy);
    }
    glEnd();
}

// ================= Manush =================

void skin()
{
    setColor(0.6f, 0.42f, 0.3f);
}

// ekta line (haat, pa, lathi er jonno)
void limb(float xa, float ya, float xb, float yb, float w)
{
    glLineWidth(w);
    glBegin(GL_LINES);
    glVertex2f(xa, ya);
    glVertex2f(xb, yb);
    glEnd();
    glLineWidth(1.0);
}

// Tupi: y = matha-r kendro
void hat(float x, float y, float s)
{
    setColor(0.9f, 0.8f, 0.35f);
    drawTri(x - 14 * s, y + 5 * s, x + 14 * s, y + 5 * s, x, y + 20 * s);
}

// Manush: pa + shorir + matha. (x, y) = payer kache, s = size
// phase = hatar somoy pa dolar angle, dress = true hole lomba poshak (shari)
void person(float x, float y, float s, float phase,
            float sr, float sg, float sb, bool dress)
{
    float sw = 9 * s * sin(phase);

    if (!dress)
    {
        skin();
        limb(x - 3 * s, y + 26 * s, x - 3 * s + sw, y, 3.0);
        limb(x + 3 * s, y + 26 * s, x + 3 * s - sw, y, 3.0);
        setColor(sr, sg, sb);
        drawRect(x - 8 * s, y + 26 * s, x + 8 * s, y + 50 * s);
    }
    else
    {
        setColor(sr, sg, sb);
        float dx[4] = {x - 8 * s, x + 8 * s, x + 11 * s, x - 11 * s};
        float dy[4] = {y + 50 * s, y + 50 * s, y + 2 * s, y + 2 * s};
        drawPolygon(dx, dy, 4);
        skin();
        limb(x - 4 * s + sw * 0.3f, y + 2 * s, x - 4 * s + sw * 0.3f, y, 3.0);
        limb(x + 4 * s - sw * 0.3f, y + 2 * s, x + 4 * s - sw * 0.3f, y, 3.0);
    }

    setColor(0.08f, 0.06f, 0.05f);               // chul
    fillCircle((int)x, (int)(y + 61 * s), (int)(8 * s));
    skin();                                      // mukh
    fillCircle((int)x, (int)(y + 57 * s), (int)(8 * s));
}

// Jele: nouka-y daariye mach dhorche, borshi-r doga dole
void fisherman(float bx, float by)
{
    float s = 0.6f;
    float px = bx + 22;
    float py = by + 2;

    person(px, py, s, 0, 0.2f, 0.6f, 0.3f, false);

    float hx = px - 10 * s;                      // borshi dhorar jaygay
    float hy = py + 36 * s;
    float tx = px - 75;                          // borshi-r doga
    float ty = py + 60 + 6 * sin(timeSec * 1.5);

    skin();
    limb(px - 7 * s, py + 48 * s, hx, hy, 2.0);
    limb(px + 6 * s, py + 46 * s, hx, hy, 2.0);

    glColor3f(0.35f * bright, 0.22f * bright, 0.1f * bright);
    limb(hx, hy, tx, ty, 2.0);                   // borshi

    float wy = by - 12 + 2 * sin(timeSec * 4);   // pani-r level
    glColor3f(0.9f * bright, 0.9f * bright, 0.9f * bright);
    limb(tx, ty, tx, wy, 1.0);                   // shuta
    setColor(0.9f, 0.1f, 0.1f);
    fillCircle((int)tx, (int)wy, 3);             // phatna

    hat(px, py + 58 * s, s);
}

// Nouka: pukure dhire dhire jay (translation) ar dole (bobbing)
void boat()
{
    float bx = 95 + timeSec * 10;
    float by = 112 + 3 * sin(timeSec * 3);

    float hx[4] = {0, 70, 58, 12};
    float hy[4] = {0, 0, -14, -14};
    setColor(0.55f, 0.3f, 0.15f);
    drawTranslated(hx, hy, 4, bx, by);
    fisherman(bx, by);

    float sx[3] = {38, 38, 66};
    float sy[3] = {2, 48, 2};
    setColor(0.97f, 0.92f, 0.8f);
    drawTranslated(sx, sy, 3, bx, by);

    glColor3f(0.3f * bright, 0.2f * bright, 0.1f * bright);
    glLineWidth(2.0);
    glBegin(GL_LINES);
    glVertex2f(bx + 38, by);
    glVertex2f(bx + 38, by + 52);
    glEnd();
    glLineWidth(1.0);
}

// Narkel gach: batashe dole (rotation)
void palm(float bx, float by, float h, float lean)
{
    float tx = bx + lean;

    setColor(0.45f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2f(bx - 7, by);
    glVertex2f(bx + 7, by);
    glVertex2f(tx + 4, by + h);
    glVertex2f(tx - 4, by + h);
    glEnd();

    // pata: ekta leaf-er shape ke kendro-r chardike ghurano
    float lx[4] = {0, 35, 80, 35};
    float ly[4] = {0, 9, 0, -9};
    float baseAngle[5] = {20, 55, 90, 125, 160};
    float sway = 6 * sin(timeSec * 2 + bx);

    setColor(0.1f, 0.5f, 0.15f);
    for (int k = 0; k < 5; k++)
    {
        double rad = (baseAngle[k] + sway) * PI / 180.0;
        float x[4], y[4];

        // Rotation: x' = x cos - y sin, y' = x sin + y cos
        for (int i = 0; i < 4; i++)
        {
            x[i] = tx + lx[i] * cos(rad) - ly[i] * sin(rad);
            y[i] = by + h + lx[i] * sin(rad) + ly[i] * cos(rad);
        }
        drawPolygon(x, y, 4);
    }

    setColor(0.35f, 0.22f, 0.1f);
    fillCircle((int)(tx - 5), (int)(by + h - 8), 5);
    fillCircle((int)(tx + 6), (int)(by + h - 11), 5);
}

void path()
{
    float x[4] = {545, 675, 625, 595};
    float y[4] = {0, 0, 110, 110};
    setColor(0.65f, 0.5f, 0.3f);
    drawPolygon(x, y, 4);
}

void hut()
{
    setColor(0.5f, 0.35f, 0.3f);                 // chimney
    drawRect(646, 205, 664, 245);

    setColor(0.85f, 0.72f, 0.5f);                // deyal
    drawRect(540, 110, 680, 185);

    setColor(0.55f, 0.35f, 0.15f);               // chal
    drawTri(522, 183, 698, 183, 610, 245);

    setColor(0.35f, 0.2f, 0.1f);                 // dorja
    drawRect(597, 110, 623, 166);

    // janala: raate jole oThe
    glColor3f(mixValue(0.4f * bright + 0.1f, 1.0f, nightAmt),
              mixValue(0.55f * bright + 0.1f, 0.85f, nightAmt),
              mixValue(0.65f * bright + 0.1f, 0.3f, nightAmt));
    drawRect(552, 128, 580, 152);
    drawRect(640, 128, 668, 152);

    glColor3f(0.3f * bright, 0.2f * bright, 0.1f * bright);
    glBegin(GL_LINES);
    glVertex2f(566, 128);  glVertex2f(566, 152);
    glVertex2f(552, 140);  glVertex2f(580, 140);
    glVertex2f(654, 128);  glVertex2f(654, 152);
    glVertex2f(640, 140);  glVertex2f(668, 140);
    glEnd();
}

// Bera: duto railing Bresenham diye, khuti line diye
void fence(int xs, int xe)
{
    setColor(0.4f, 0.27f, 0.12f);
    glPointSize(3.0);
    bresenhamLine(xs, 100, xe, 100);
    bresenhamLine(xs, 116, xe, 116);
    glPointSize(2.0);

    glLineWidth(3.0);
    glBegin(GL_LINES);
    for (int x = xs; x <= xe; x += 18)
    {
        glVertex2f(x, 92);
        glVertex2f(x, 124);
    }
    glEnd();
    glLineWidth(1.0);
}

// Chimney-r dhoa: upore uthe, boro hoy (scaling), dhire mishe jay
void smoke()
{
    for (int i = 0; i < 4; i++)
    {
        float ph = fmod(timeSec * 0.5 + i * 0.25, 1.0);
        glColor4f(0.85f * bright, 0.85f * bright, 0.85f * bright, 0.55f * (1 - ph));
        fillCircle((int)(655 + 25 * ph + 6 * sin(ph * 8)),
                   (int)(250 + 80 * ph),
                   (int)(5 + 14 * ph));
    }
}

// Goru: bam theke dane hete jay (translation), pa dole (swing)
void cow()
{
    float cx = -140 + timeSec * 60;
    float cy = 28;

    float lx[4] = {8, 20, 50, 62};
    setColor(0.35f, 0.25f, 0.18f);
    for (int i = 0; i < 4; i++)
    {
        float off = 7 * sin(timeSec * 8 + (i % 2) * PI);
        float x[4] = {cx + lx[i], cx + lx[i] + 7, cx + lx[i] + 7 + off, cx + lx[i] + off};
        float y[4] = {cy + 26, cy + 26, cy, cy};
        drawPolygon(x, y, 4);
    }

    setColor(0.92f, 0.88f, 0.82f);               // shorir
    drawRect(cx, cy + 22, cx + 75, cy + 54);

    setColor(0.4f, 0.25f, 0.15f);                // dag
    fillCircle((int)(cx + 22), (int)(cy + 40), 8);
    fillCircle((int)(cx + 52), (int)(cy + 34), 7);

    setColor(0.92f, 0.88f, 0.82f);               // matha
    drawRect(cx + 75, cy + 36, cx + 98, cy + 58);
    setColor(0.4f, 0.25f, 0.15f);
    drawRect(cx + 90, cy + 38, cx + 98, cy + 46);
    glColor3f(0, 0, 0);
    fillCircle((int)(cx + 86), (int)(cy + 52), 2);

    glColor3f(0.35f * bright, 0.25f * bright, 0.18f * bright);   // lej
    glLineWidth(2.0);
    glBegin(GL_LINES);
    glVertex2f(cx, cy + 50);
    glVertex2f(cx - 12 + 4 * sin(timeSec * 5), cy + 30);
    glEnd();
    glLineWidth(1.0);
}

// Krishok: goru-r pichone lathi hate hete jay
void farmer()
{
    float cowX = -140 + timeSec * 60;
    float fx = cowX - 45;
    float fy = 28;
    float s = 0.72f;
    float phase = timeSec * 8;
    float sw = 9 * s * sin(phase);

    person(fx, fy, s, phase, 0.95f, 0.95f, 0.9f, false);

    setColor(0.2f, 0.35f, 0.6f);                 // lungi
    float lx[4] = {fx - 9 * s, fx + 9 * s, fx + 10 * s, fx - 10 * s};
    float ly[4] = {fy + 27 * s, fy + 27 * s, fy + 10 * s, fy + 10 * s};
    drawPolygon(lx, ly, 4);

    skin();
    limb(fx - 8 * s, fy + 48 * s, fx - 8 * s - sw * 0.6f, fy + 28 * s, 2.5);
    limb(fx + 8 * s, fy + 48 * s, fx + 16 * s, fy + 38 * s, 2.5);

    setColor(0.4f, 0.25f, 0.1f);                 // lathi
    limb(fx + 14 * s, fy + 40 * s, fx + 46 * s, fy + 8 * s, 2.5);

    hat(fx, fy + 58 * s, s);
}

// Bou: matha-y kolshi niye pukur theke ghore jay
void woman()
{
    if (timeSec > 9.0f)
        return;

    float u = clamp01((timeSec - 2.0f) / 7.0f);  // 2s-e shuru, 9s-e ghore dhoke
    float wx = 335 + u * 273;
    float wy = 108;
    float s = 0.65f;
    float phase = (timeSec >= 2.0f) ? timeSec * 7 : 0;

    person(wx, wy, s, phase, 0.85f, 0.15f, 0.25f, true);

    skin();
    limb(wx - 8 * s, wy + 46 * s, wx - 11 * s, wy + 72 * s, 2.5);
    limb(wx + 8 * s, wy + 46 * s, wx + 11 * s, wy + 72 * s, 2.5);

    setColor(0.8f, 0.42f, 0.2f);                 // kolshi
    drawEllipse(wx, wy + 77 * s, 10 * s, 11 * s);
}

// Chele: dourai ar ghuri urai
void childWithKite()
{
    if (timeSec > 12.5f)
        return;

    float cx = 455 + 45 * sin(timeSec * 0.9);
    float cy = 62;
    float s = 0.5f;

    person(cx, cy, s, timeSec * 12, 0.2f, 0.4f, 0.9f, false);

    float hx = cx + 18 * s;                      // ghuri-r shuta dhora haat
    float hy = cy + 66 * s;
    skin();
    limb(cx + 8 * s, cy + 48 * s, hx, hy, 2.0);
    limb(cx - 8 * s, cy + 48 * s, cx - 8 * s - 5 * sin(timeSec * 12), cy + 30 * s, 2.0);

    // ghuri: batashe dole (rotation)
    float kx = cx + 90 + 20 * sin(timeSec * 1.3);
    float ky = 400 + 20 * sin(timeSec * 1.7);
    float rx[4] = {0, 14, 0, -14};
    float ry[4] = {26, 0, -26, 0};
    double rad = 12 * sin(timeSec * 3) * PI / 180.0;
    float x[4], y[4];

    // Rotation: x' = x cos - y sin, y' = x sin + y cos
    for (int i = 0; i < 4; i++)
    {
        x[i] = kx + rx[i] * cos(rad) - ry[i] * sin(rad);
        y[i] = ky + rx[i] * sin(rad) + ry[i] * cos(rad);
    }

    glColor3f(0.95f * bright, 0.95f * bright, 0.95f * bright);
    limb(hx, hy, x[2], y[2], 1.0);               // shuta

    setColor(1.0f, 0.25f, 0.25f);
    drawPolygon(x, y, 4);
    setColor(1.0f, 0.85f, 0.2f);
    limb(x[0], y[0], x[2], y[2], 1.5);
    limb(x[1], y[1], x[3], y[3], 1.5);

    setColor(1.0f, 0.5f, 0.5f);                  // ghuri-r lej
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < 7; i++)
        glVertex2f(x[2] + 5 * sin(i * 1.3 + timeSec * 5), y[2] - 9 * i);
    glEnd();
}

// Raate jonaki pokar alo
void fireflies()
{
    if (nightAmt <= 0)
        return;

    glPointSize(5.0);
    glBegin(GL_POINTS);
    for (int i = 0; i < 7; i++)
    {
        float fx = 120 + i * 95 + 30 * sin(timeSec * 1.5 + i);
        float fy = 170 + 25 * sin(timeSec * 2.1 + i * 2);
        float a = nightAmt * (0.5f + 0.5f * sin(timeSec * 6 + i));
        glColor4f(0.9f, 1.0f, 0.3f, a);
        glVertex2f(fx, fy);
    }
    glEnd();
    glPointSize(2.0);
}

// Shuru-te kalo theke ashe (fade in), shesh-e abar kalo hoye jay (fade out)
void fadeOverlay()
{
    float a = 0;
    if (timeSec < 1.5f)
        a = 1 - timeSec / 1.5f;
    else if (timeSec > 13.0f)
        a = 0.7f * (timeSec - 13.0f) / 2.0f;

    if (a > 0)
    {
        glColor4f(0, 0, 0, a);
        drawRect(0, 0, 800, 600);
    }
}

void texts()
{
    if (timeSec < 3.0f)
    {
        float a = clamp01((3.0f - timeSec) / 0.7f);
        centerText("A Day in the Village", 470, GLUT_BITMAP_TIMES_ROMAN_24, a);
        centerText("from sunrise to moonlight", 440, GLUT_BITMAP_HELVETICA_18, a);
    }

    if (timeSec > 13.3f)
    {
        float a = clamp01((timeSec - 13.3f) / 1.0f);
        centerText("THE END", 330, GLUT_BITMAP_TIMES_ROMAN_24, a);
        centerText("Thank you for watching", 295, GLUT_BITMAP_HELVETICA_18, a);
        centerText("Press R to replay", 40, GLUT_BITMAP_HELVETICA_12, a);
    }
}

void init()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
    glPointSize(2.0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void display()
{
    computeDay();
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    stars();
    moon();
    sun();
    clouds();
    birds();

    farTrees();
    ground();
    pond();
    boat();
    palm(380, 150, 150, 18);
    palm(765, 135, 170, -15);
    path();
    hut();
    fence(430, 520);
    fence(700, 790);
    smoke();
    cow();
    farmer();
    woman();
    childWithKite();
    fireflies();

    fadeOverlay();
    texts();

    glutSwapBuffers();
}

// Prottek ~16 ms-e somoy update kore abar display() chalay
void timer(int value)
{
    timeSec = (glutGet(GLUT_ELAPSED_TIME) - startTime) / 1000.0;
    if (timeSec > TOTAL)
        timeSec = TOTAL;

    glutPostRedisplay();

    if (timeSec < TOTAL)
        glutTimerFunc(16, timer, 0);
}

// R chaple movie shuru theke (shudhu shesh hole)
void keyboard(unsigned char key, int x, int y)
{
    if ((key == 'r' || key == 'R') && timeSec >= TOTAL)
    {
        startTime = glutGet(GLUT_ELAPSED_TIME);
        timeSec = 0;
        glutTimerFunc(0, timer, 0);
    }
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 50);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);

    glutCreateWindow("A Day in the Village");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    startTime = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();

    return 0;
}
