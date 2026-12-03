/* MiniLLM - assistant "aide-memoire" pour NumWorks (.nwa)
   Principe : un mini moteur de recherche semantique-lite (mots-cles + prefixes)
   sur une base de formules maths/physique/chimie. Aucun reseau, ~quelques Ko de RAM. */
#include "eadk.h"
#include "kb.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "MiniLLM";
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

#define BLACK  0x0000
#define WHITE  0xFFFF
#define BLUE   0x041F
#define GREY   0x8410
#define ORANGE 0xFD20

#define COLS     44   /* caracteres par ligne (police 7 px) */
#define MAXQ     40
#define MAXLINES 40
#define VISIBLE  12
#define TOKLEN   16
#define MAXTOK   12

/* ---------- Dessin ---------- */
static void fill(int x, int y, int w, int h, uint16_t c) {
  eadk_display_push_rect_uniform((eadk_rect_t){x, y, w, h}, c);
}
static void text(const char *s, int x, int y, bool large, uint16_t fg, uint16_t bg) {
  eadk_display_draw_string(s, (eadk_point_t){x, y}, large, fg, bg);
}

/* ---------- "Modele" : tokenisation + score ---------- */
static int tokenize(const char *s, char out[][TOKLEN], int max) {
  int n = 0, l = 0;
  for (;; s++) {
    char c = *s;
    if (c >= 'A' && c <= 'Z') c += 32;
    bool alnum = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
    if (alnum) {
      if (l < TOKLEN - 1) out[n][l++] = c;
    } else {
      if (l > 0) {
        out[n][l] = 0;
        n++;
        l = 0;
        if (n >= max) return n;
      }
      if (!c) break;
    }
  }
  return n;
}

static int tokscore(const char *a, const char *b) {
  int la = (int)strlen(a), lb = (int)strlen(b);
  if (la == lb && strcmp(a, b) == 0) return 3;
  int p = 0;
  while (a[p] && a[p] == b[p]) p++;
  int m = la < lb ? la : lb;
  if (m >= 3 && (p >= 4 || p == m)) return 1; /* meme racine / prefixe */
  return 0;
}

static int entry_score(char q[][TOKLEN], int nq, const entry_t *e) {
  char kt[MAXTOK + 8][TOKLEN];
  int nk = tokenize(e->kw, kt, MAXTOK + 8);
  /* le titre compte aussi */
  char tt[6][TOKLEN];
  int nt = tokenize(e->title, tt, 6);
  int total = 0;
  for (int i = 0; i < nq; i++) {
    int best = 0;
    for (int j = 0; j < nk; j++) {
      int s = tokscore(q[i], kt[j]);
      if (s > best) best = s;
    }
    for (int j = 0; j < nt; j++) {
      int s = tokscore(q[i], tt[j]) + 1;
      if (s > 1 && s > best) best = s;
    }
    total += best;
  }
  return total;
}

static int search(const char *query, int top[3]) {
  char q[MAXTOK][TOKLEN];
  int nq = tokenize(query, q, MAXTOK);
  int scores[KB_COUNT];
  for (int i = 0; i < KB_COUNT; i++) scores[i] = entry_score(q, nq, &KB[i]);
  int found = 0;
  for (int r = 0; r < 3; r++) {
    int bi = -1, bs = 0;
    for (int i = 0; i < KB_COUNT; i++) {
      if (scores[i] > bs) { bs = scores[i]; bi = i; }
    }
    if (bi < 0) break;
    top[found++] = bi;
    scores[bi] = 0;
  }
  return found;
}

/* ---------- Mise en page ---------- */
static int wrap(const char *s, const char **ls, int *ll, int maxl) {
  int n = 0;
  while (*s && n < maxl) {
    int i = 0, last = -1;
    while (s[i] && s[i] != '\n' && i < COLS) {
      if (s[i] == ' ') last = i;
      i++;
    }
    int len = i;
    if (s[i] && s[i] != '\n' && s[i] != ' ' && last > 0) len = last;
    ls[n] = s;
    ll[n] = len;
    n++;
    s += len;
    if (*s == ' ' || *s == '\n') s++;
  }
  return n;
}

/* ---------- Clavier a l'ecran ---------- */
#define GR 5
#define GC 8
static const char GRID[GR][GC + 1] = {
  "abcdefgh", "ijklmnop", "qrstuvwx", "yz012345", "6789 +-*"
};

/* ---------- Etat ---------- */
static char query[MAXQ + 1];
static int qlen = 0;
static int cx = 0, cy = 0;
static int mode = 0; /* 0 = saisie, 1 = reponse */
static int top[3], nres = 0, cur = 0, scroll = 0;
static const char *lines[MAXLINES];
static int llen[MAXLINES];
static int nlines = 0;

static void draw_input(void) {
  fill(0, 0, 320, 240, WHITE);
  fill(0, 0, 320, 24, BLUE);
  text("MiniLLM - pose ta question", 8, 5, false, WHITE, BLUE);
  fill(8, 30, 304, 24, WHITE);
  fill(8, 30, 304, 1, GREY);
  fill(8, 54, 304, 1, GREY);
  char buf[MAXQ + 2];
  memcpy(buf, query, qlen);
  buf[qlen] = '_';
  buf[qlen + 1] = 0;
  text(buf, 12, 36, false, BLACK, WHITE);
  for (int r = 0; r < GR; r++) {
    for (int c = 0; c < GC; c++) {
      bool sel = (r == cy && c == cx);
      uint16_t bg = sel ? ORANGE : WHITE;
      fill(16 + c * 36, 66 + r * 26, 34, 24, bg);
      char s[2] = {GRID[r][c] == ' ' ? '_' : GRID[r][c], 0};
      text(s, 16 + c * 36 + 13, 66 + r * 26 + 5, false, BLACK, bg);
    }
  }
  text("OK:lettre  Suppr:effacer  EXE:chercher", 8, 202, false, GREY, WHITE);
  text("ex: derivee, second degre, ohm, pH...", 8, 218, false, GREY, WHITE);
}

static void load_answer(void) {
  nlines = wrap(KB[top[cur]].body, lines, llen, MAXLINES);
  scroll = 0;
}

static void draw_answer(void) {
  fill(0, 0, 320, 240, WHITE);
  fill(0, 0, 320, 24, BLUE);
  if (nres == 0) {
    text("Aucune reponse", 8, 5, false, WHITE, BLUE);
    text("Essaie d'autres mots-cles :", 8, 40, false, BLACK, WHITE);
    text("derivee, integrale, suite, proba,", 8, 58, false, BLACK, WHITE);
    text("vecteur, complexe, force, energie,", 8, 74, false, BLACK, WHITE);
    text("ohm, mole, constantes, conversion...", 8, 90, false, BLACK, WHITE);
    text("Back : retour", 8, 218, false, GREY, WHITE);
    return;
  }
  char head[COLS + 1];
  strncpy(head, KB[top[cur]].title, COLS - 8);
  head[COLS - 8] = 0;
  text(head, 8, 5, false, WHITE, BLUE);
  char idx[8] = {'<', (char)('1' + cur), '/', (char)('0' + nres), '>', 0};
  text(idx, 320 - 8 - 5 * 7, 5, false, WHITE, BLUE);
  for (int i = 0; i < VISIBLE; i++) {
    int k = scroll + i;
    if (k >= nlines) break;
    char buf[COLS + 1];
    int l = llen[k] > COLS ? COLS : llen[k];
    memcpy(buf, lines[k], l);
    buf[l] = 0;
    text(buf, 8, 30 + i * 15, false, BLACK, WHITE);
  }
  if (scroll > 0) text("^", 308, 30, false, GREY, WHITE);
  if (scroll + VISIBLE < nlines) text("v", 308, 200, false, GREY, WHITE);
  text("Haut/Bas:defiler  G/D:autres  Back", 8, 218, false, GREY, WHITE);
}

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;
  eadk_keyboard_state_t prev = 0;
  bool dirty = true;
  while (true) {
    eadk_keyboard_state_t now = eadk_keyboard_scan();
#define PRESSED(k) (eadk_keyboard_key_down(now, (k)) && !eadk_keyboard_key_down(prev, (k)))
    if (mode == 0) {
      if (PRESSED(eadk_key_left))  { cx = (cx + GC - 1) % GC; dirty = true; }
      if (PRESSED(eadk_key_right)) { cx = (cx + 1) % GC; dirty = true; }
      if (PRESSED(eadk_key_up))    { cy = (cy + GR - 1) % GR; dirty = true; }
      if (PRESSED(eadk_key_down))  { cy = (cy + 1) % GR; dirty = true; }
      if (PRESSED(eadk_key_ok) && qlen < MAXQ) {
        query[qlen++] = GRID[cy][cx];
        query[qlen] = 0;
        dirty = true;
      }
      if (PRESSED(eadk_key_backspace) && qlen > 0) {
        query[--qlen] = 0;
        dirty = true;
      }
      if (PRESSED(eadk_key_exe)) {
        nres = search(query, top);
        cur = 0;
        if (nres > 0) load_answer();
        mode = 1;
        dirty = true;
      }
    } else {
      if (PRESSED(eadk_key_back)) { mode = 0; dirty = true; }
      if (nres > 0) {
        if (PRESSED(eadk_key_down) && scroll + VISIBLE < nlines) { scroll++; dirty = true; }
        if (PRESSED(eadk_key_up) && scroll > 0) { scroll--; dirty = true; }
        if (PRESSED(eadk_key_right)) { cur = (cur + 1) % nres; load_answer(); dirty = true; }
        if (PRESSED(eadk_key_left))  { cur = (cur + nres - 1) % nres; load_answer(); dirty = true; }
      }
    }
    prev = now;
    if (dirty) {
      if (mode == 0) draw_input(); else draw_answer();
      dirty = false;
    }
    eadk_timing_msleep(25);
  }
  return 0;
}
