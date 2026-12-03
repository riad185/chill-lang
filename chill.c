/* CHILL — a real installable coding language.
 * Compiled C interpreter. Installs to /usr/local/bin via install.sh so you
 * can run `chill file.chill` from anywhere on your device.
 *
 *   cc -O2 -o chill chill.c -lm
 *   ./install.sh
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_TOKENS 8192
#define MAX_VARS 512
#define MAX_FUNCS 128
#define MAX_PARAMS 16
#define MAX_STMTS 8192
#define STR_MAX 512
#define MAX_LISTS 256
#define LIST_SIZE 256

typedef enum { TOK_EOF, TOK_NUM, TOK_STR, TOK_IDENT, TOK_KEYWORD, TOK_OP, TOK_NEWLINE } Tk;
typedef struct { Tk kind; char text[STR_MAX]; double num; int line; } Token;
static Token tokens[MAX_TOKENS];
static int ntok = 0, pos = 0;
static char *src = NULL;

typedef struct { char name[STR_MAX]; int is_str; double num; char str[STR_MAX]; } Value;
static Value gvar[MAX_VARS];
static int gvarc = 0;
static Value *findv(const char *n) {
    for (int i = 0; i < gvarc; i++)
        if (!strcmp(gvar[i].name, n)) return &gvar[i];
    if (gvarc < MAX_VARS) {
        Value *v = &gvar[gvarc++];
        strcpy(v->name, n); v->is_str = 0; v->num = 0; v->str[0] = 0;
        return v;
    }
    return NULL;
}

typedef struct { char name[STR_MAX]; Value items[LIST_SIZE]; int len; } List;
static List glist[MAX_LISTS];
static int glistc = 0;
static List *findlist(const char *n) {
    for (int i = 0; i < glistc; i++)
        if (!strcmp(glist[i].name, n)) return &glist[i];
    if (glistc < MAX_LISTS) {
        List *l = &glist[glistc++];
        strcpy(l->name, n); l->len = 0;
        return l;
    }
    return NULL;
}

typedef struct Node Node;
typedef struct Stmt Stmt;
typedef enum { EX_NUM, EX_STR, EX_VAR, EX_BIN, EX_UNI, EX_CALL, EX_LIST_GET } Ek;
struct Node {
    Ek k; double num; char str[STR_MAX]; char op[8];
    Node *l, *r; char cname[STR_MAX]; Node *args[8]; int argc;
};
typedef enum { ST_PRINT, ST_ASSIGN, ST_IF, ST_REPEAT, ST_FUNC, ST_CALL,
               ST_INPUT, ST_LIST_SET, ST_SYSTEM, ST_FILE_WRITE, ST_FILE_READ } Sk;
struct Stmt {
    Sk k; int line;
    Node *ex;
    char name[STR_MAX];
    Node *cond; Stmt *ib; int ilen; Stmt *eb; int elen;
    Node *cnt; Stmt *rb; int rlen;
    char params[MAX_PARAMS][STR_MAX]; int pn; Stmt *fb; int flen;
    Node *cargs[8]; int cn;
    char prompt[STR_MAX];
    char lname[STR_MAX];
    Node *lidx;
    Node *sys_expr;
    Node *w_path, *w_content;
    Node *r_path;
    char fvar[STR_MAX];
};

/* forward declarations */
static Value eval_node(Node *n);
static void exec(Stmt *s, int len);

static Stmt *gfuncs[MAX_FUNCS]; static int gfunclen[MAX_FUNCS]; static char gfuncname[MAX_FUNCS][STR_MAX];
static char gfuncparams[MAX_FUNCS][MAX_PARAMS][STR_MAX]; static int gfuncpn[MAX_FUNCS]; static int gfunc_count = 0;

static Node *n_num(double v) { Node *n = calloc(1, sizeof(Node)); n->k = EX_NUM; n->num = v; return n; }
static Node *n_str(const char *s) { Node *n = calloc(1, sizeof(Node)); n->k = EX_STR; strcpy(n->str, s); return n; }
static Node *n_var(const char *s) { Node *n = calloc(1, sizeof(Node)); n->k = EX_VAR; strcpy(n->str, s); return n; }
static Node *n_bin(Node *l, const char *o, Node *r) { Node *n = calloc(1, sizeof(Node)); n->k = EX_BIN; strcpy(n->op, o); n->l = l; n->r = r; return n; }
static Node *n_uni(const char *o, Node *r) { Node *n = calloc(1, sizeof(Node)); n->k = EX_UNI; strcpy(n->op, o); n->r = r; return n; }
static Node *n_call(const char *nm, Node **a, int c) { Node *n = calloc(1, sizeof(Node)); n->k = EX_CALL; strcpy(n->cname, nm); for (int i = 0; i < c; i++) n->args[i] = a[i]; n->argc = c; return n; }
static Node *n_list_get(Node *lv, Node *idx) { Node *n = calloc(1, sizeof(Node)); n->k = EX_LIST_GET; n->l = lv; n->r = idx; return n; }

static int iskw(const char *w) {
    static const char *k[] = {"say","is","is not","then","end","else","to","repeat","times","if","what","->","system","write","read","append",NULL};
    for (int i = 0; k[i]; i++) if (!strcmp(w, k[i])) return 1;
    return 0;
}
static void tok(void) {
    int i = 0, line = 1, n = 0;
    while (src[i]) {
        while (src[i] == ' ' || src[i] == '\t' || src[i] == '\r') i++;
        if (src[i] == '\n') { i++; line++; tokens[n].kind = TOK_NEWLINE; strcpy(tokens[n].text, "\n"); tokens[n].line = line; n++; continue; }
        if (src[i] == '#') { while (src[i] && src[i] != '\n') i++; continue; }
        if (!src[i]) break;
        Token t; t.line = line; t.num = 0; t.text[0] = 0;
        if (src[i] == '"' || src[i] == '\'') {
            char q = src[i++]; int k = 0;
            while (src[i] && src[i] != q) {
                if (src[i] == '\\' && src[i + 1]) { char e = src[++i]; if (e == 'n') t.text[k++] = '\n'; else if (e == 't') t.text[k++] = '\t'; else t.text[k++] = e; }
                else t.text[k++] = src[i++];
            }
            t.text[k] = 0; if (src[i]) i++; t.kind = TOK_STR; tokens[n++] = t; continue;
        }
        if (isdigit((unsigned char)src[i]) || (src[i] == '.' && isdigit((unsigned char)src[i + 1]))) {
            char b[STR_MAX]; int k = 0;
            while (src[i] && (isdigit((unsigned char)src[i]) || src[i] == '.')) b[k++] = src[i++];
            b[k] = 0; t.kind = TOK_NUM; t.num = atof(b); strcpy(t.text, b); tokens[n++] = t; continue;
        }
        if (isalpha((unsigned char)src[i]) || src[i] == '_') {
            char b[STR_MAX]; int k = 0;
            while (src[i] && (isalnum((unsigned char)src[i]) || src[i] == '_')) b[k++] = src[i++];
            b[k] = 0;
            if (!strcmp(b, "is") && src[i] == ' ') { int j = i + 1; while (src[j] == ' ') j++; if (!strncmp(src + j, "not", 3)) { strcpy(t.text, "is not"); t.kind = TOK_KEYWORD; tokens[n++] = t; i = j + 3; continue; } }
            t.kind = iskw(b) ? TOK_KEYWORD : TOK_IDENT; strcpy(t.text, b); tokens[n++] = t; continue;
        }
        if (src[i] == '-' && src[i + 1] == '>') { t.kind = TOK_KEYWORD; strcpy(t.text, "->"); tokens[n++] = t; i += 2; continue; }
        if (strchr("+-*/<>=!():,?\"", src[i])) {
            char o[3] = { src[i], 0, 0 };
            if ((src[i] == '<' || src[i] == '>' || src[i] == '=' || src[i] == '!') && src[i + 1] == '=') { o[1] = '='; i++; }
            t.kind = TOK_OP; strcpy(t.text, o); tokens[n++] = t; i++; continue; }
        if (src[i] == '[') { t.kind = TOK_OP; strcpy(t.text, "["); tokens[n++] = t; i++; continue; }
        if (src[i] == ']') { t.kind = TOK_OP; strcpy(t.text, "]"); tokens[n++] = t; i++; continue; }
        i++;
    }
    tokens[n].kind = TOK_EOF; strcpy(tokens[n].text, ""); tokens[n].line = line; ntok = n + 1;
}
static Token pk(void) { return tokens[pos]; }
static Token nx(void) { return tokens[pos++]; }
static void cnl(void) { while (pk().kind == TOK_NEWLINE) nx(); }

static Node *pr_eq(void);
static Node *pr_primary(void) {
    Token t = pk();
    if (t.kind == TOK_NUM) { nx(); return n_num(t.num); }
    if (t.kind == TOK_STR) { nx(); return n_str(t.text); }
    if (t.kind == TOK_IDENT) {
        nx();
        if (pk().kind == TOK_OP && !strcmp(pk().text, "(")) {
            nx(); Node *a[8]; int c = 0;
            if (!(pk().kind == TOK_OP && !strcmp(pk().text, ")"))) { a[c++] = pr_eq(); while (pk().kind == TOK_OP && !strcmp(pk().text, ",")) { nx(); a[c++] = pr_eq(); } }
            nx();
            return n_call(t.text, a, c);
        }
        if (pk().kind == TOK_OP && !strcmp(pk().text, "[")) {
            nx(); Node *idx = pr_eq(); nx(); /* ] */
            return n_list_get(n_var(t.text), idx);
        }
        return n_var(t.text);
    }
    if (t.kind == TOK_OP && !strcmp(t.text, "(")) { nx(); Node *e = pr_eq(); nx(); return e; }
    if (t.kind == TOK_OP && (!strcmp(t.text, "-") || !strcmp(t.text, "!"))) { char o[8]; strcpy(o, t.text); nx(); return n_uni(o, pr_primary()); }
    fprintf(stderr, "chill: unexpected '%s' line %d\n", t.text, t.line); exit(1);
}
static Node *pr_mul(void) { Node *l = pr_primary(); while (pk().kind == TOK_OP && (!strcmp(pk().text, "*") || !strcmp(pk().text, "/"))) { char o[8]; strcpy(o, nx().text); l = n_bin(l, o, pr_primary()); } return l; }
static Node *pr_add(void) { Node *l = pr_mul(); while (pk().kind == TOK_OP && (!strcmp(pk().text, "+") || !strcmp(pk().text, "-"))) { char o[8]; strcpy(o, nx().text); l = n_bin(l, o, pr_mul()); } return l; }
static Node *pr_cmp(void) { Node *l = pr_add(); while (pk().kind == TOK_OP && (!strcmp(pk().text, "<") || !strcmp(pk().text, ">") || !strcmp(pk().text, "<=") || !strcmp(pk().text, ">=") || !strcmp(pk().text, "==") || !strcmp(pk().text, "!="))) { char o[8]; strcpy(o, nx().text); l = n_bin(l, o, pr_add()); } return l; }
static Node *pr_eq(void) { Node *l = pr_cmp(); while (pk().kind == TOK_KEYWORD && (!strcmp(pk().text, "is") || !strcmp(pk().text, "is not"))) { char o[8]; strcpy(o, nx().text); l = n_bin(l, o, pr_cmp()); } return l; }

static Stmt *pr_stmt(void);
static int pr_block(Stmt *out, int stop_else) {
    int len = 0; cnl();
    while (pk().kind != TOK_EOF) {
        Token t = pk();
        if (t.kind == TOK_KEYWORD && (!strcmp(t.text, "end") || (stop_else && !strcmp(t.text, "else")))) {
            if (!strcmp(t.text, "end")) { nx(); cnl(); return len; }
            if (stop_else && !strcmp(t.text, "else")) { return len; }
        }
        out[len++] = *pr_stmt(); cnl();
    }
    return len;
}
static Stmt *pr_stmt(void) {
    Token t = pk(); Stmt *s = calloc(1, sizeof(Stmt)); s->k = ST_PRINT; s->line = t.line;
    s->sys_expr = NULL; s->w_path = NULL; s->w_content = NULL; s->r_path = NULL;
    s->lidx = NULL;
    if (t.kind == TOK_KEYWORD && !strcmp(t.text, "say")) { nx(); s->k = ST_PRINT; s->ex = pr_eq(); return s; }
    if (t.kind == TOK_KEYWORD && !strcmp(t.text, "what")) {
        nx(); char p[STR_MAX] = ""; int pk2 = 0;
        while (pk().kind != TOK_EOF) {
            Token pt = pk();
            if (pt.kind == TOK_OP && !strcmp(pt.text, "?")) break;
            if (pt.kind == TOK_STR || pt.kind == TOK_IDENT || pt.kind == TOK_KEYWORD) {
                if (pk2) { p[pk2++] = ' '; } int l = strlen(pt.text); memcpy(p + pk2, pt.text, l); pk2 += l; nx();
            } else { fprintf(stderr, "chill: what expects words\n"); exit(1); }
        }
        nx(); nx(); Token vt = nx();
        s->k = ST_INPUT; strcpy(s->name, vt.text); strcpy(s->prompt, p); return s;
    }
    if (t.kind == TOK_KEYWORD && !strcmp(t.text, "to")) {
        nx(); Token fn = nx(); strcpy(s->name, fn.text);
        while (pk().kind == TOK_IDENT) { Token p = nx(); strcpy(s->params[s->pn++], p.text); }
        nx(); /* : */
        s->k = ST_FUNC; s->fb = calloc(MAX_STMTS, sizeof(Stmt)); s->flen = pr_block(s->fb, 0); return s;
    }
    if (t.kind == TOK_KEYWORD && !strcmp(t.text, "if")) {
        nx(); s->k = ST_IF; s->cond = pr_eq(); nx(); /* then */
        s->ib = calloc(MAX_STMTS, sizeof(Stmt)); s->ilen = pr_block(s->ib, 1);
        if (pk().kind == TOK_KEYWORD && !strcmp(pk().text, "else")) { nx(); s->eb = calloc(MAX_STMTS, sizeof(Stmt)); s->elen = pr_block(s->eb, 0); }
        return s;
    }
    if (t.kind == TOK_KEYWORD && !strcmp(t.text, "repeat")) {
        nx(); s->k = ST_REPEAT; s->cnt = pr_eq(); nx(); /* times */
        s->rb = calloc(MAX_STMTS, sizeof(Stmt)); s->rlen = pr_block(s->rb, 0); return s;
    }
    if (t.kind == TOK_KEYWORD && !strcmp(t.text, "system")) {
        nx(); s->k = ST_SYSTEM; s->sys_expr = pr_eq(); return s;
    }
    if (t.kind == TOK_KEYWORD && !strcmp(t.text, "write")) {
        nx(); s->k = ST_FILE_WRITE; s->w_path = pr_eq(); s->w_content = pr_eq(); return s;
    }
    if (t.kind == TOK_KEYWORD && !strcmp(t.text, "read")) {
        nx(); s->k = ST_FILE_READ; s->r_path = pr_eq(); nx(); /* -> */ Token vn = nx(); strcpy(s->fvar, vn.text); return s;
    }
    if (t.kind == TOK_KEYWORD && !strcmp(t.text, "append")) {
        nx(); s->k = ST_LIST_SET; s->w_path = pr_eq(); nx(); /* to */ Token vn = nx(); strcpy(s->lname, vn.text); s->lidx = NULL; s->ex = s->w_path; return s;
    }
    if (t.kind == TOK_IDENT) {
        Token nm = nx();
        if (pk().kind == TOK_KEYWORD && !strcmp(pk().text, "is")) { nx(); s->k = ST_ASSIGN; strcpy(s->name, nm.text); s->ex = pr_eq(); return s; }
        if (pk().kind == TOK_OP && !strcmp(pk().text, "[")) {
            nx(); Node *idx = pr_eq(); nx(); /* ] */
            nx(); /* is */
            s->k = ST_LIST_SET; strcpy(s->lname, nm.text); s->lidx = idx; s->ex = pr_eq(); return s;
        }
        s->k = ST_CALL; strcpy(s->name, nm.text); Node *a[8]; int c = 0;
        while (pk().kind != TOK_NEWLINE && pk().kind != TOK_EOF) { a[c++] = pr_eq(); }
        for (int i = 0; i < c; i++) { s->cargs[i] = a[i]; } s->cn = c; return s;
    }
    s->k = ST_PRINT; s->ex = pr_eq(); return s;
}

static Value eval_node(Node *n);
static int truthy(Value v);

static Value lcl_vars[MAX_VARS];
static int lcl_count = 0;
static Value *lfv(const char *n) {
    for (int i = 0; i < lcl_count; i++) if (!strcmp(lcl_vars[i].name, n)) return &lcl_vars[i];
    if (lcl_count < MAX_VARS) { Value *v = &lcl_vars[lcl_count++]; strcpy(v->name, n); v->is_str = 0; v->num = 0; v->str[0] = 0; return v; }
    return NULL;
}
static Value *lookupv(const char *n) {
    for (int i = 0; i < lcl_count; i++) if (!strcmp(lcl_vars[i].name, n)) return &lcl_vars[i];
    return findv(n);
}

static Value eval_node(Node *n) {
    Value r; r.is_str = 0; r.num = 0; r.str[0] = 0;
    if (!n) return r;
    switch (n->k) {
        case EX_NUM: r.num = n->num; return r;
        case EX_STR: r.is_str = 1; strcpy(r.str, n->str); return r;
        case EX_VAR: { Value *v = lookupv(n->str); return v ? *v : r; }
        case EX_CALL: {
            int fi = -1;
            for (int i = 0; i < gfunc_count; i++) if (!strcmp(gfuncname[i], n->cname)) { fi = i; break; }
            if (fi < 0) { fprintf(stderr, "chill: unknown '%s'\n", n->cname); exit(1); }
            if (gfuncpn[fi] != n->argc) { fprintf(stderr, "chill: %s wants %d args got %d\n", n->cname, gfuncpn[fi], n->argc); exit(1); }
            int old = lcl_count;
            for (int i = 0; i < n->argc; i++) { Value *v = lfv(gfuncparams[fi][i]); Value a = eval_node(n->args[i]); v->is_str = a.is_str; v->num = a.num; strcpy(v->str, a.str); }
            exec(gfuncs[fi], gfunclen[fi]);
            lcl_count = old;
            r.is_str = 0; r.num = 0; r.str[0] = 0;
            return r;
        }
        case EX_LIST_GET: {
            Value iv = eval_node(n->r);
            const char *lname = (n->l->k == EX_VAR) ? n->l->str : eval_node(n->l).str;
            List *l = findlist(lname);
            if (!l) return r;
            int idx = (int)iv.num;
            if (idx < 0 || idx >= l->len) return r;
            return l->items[idx];
        }
        case EX_BIN: {
            Value a = eval_node(n->l), b = eval_node(n->r);
            if (!strcmp(n->op, "+")) {
                if (a.is_str || b.is_str) {
                    char c[STR_MAX * 2];
                    if (a.is_str && b.is_str) sprintf(c, "%s%s", a.str, b.str);
                    else if (a.is_str) sprintf(c, "%s%g", a.str, b.num);
                    else sprintf(c, "%g%s", a.num, b.str);
                    r.is_str = 1; strcpy(r.str, c);
                } else r.num = a.num + b.num;
                return r;
            }
            if (!strcmp(n->op, "-")) { r.num = a.num - b.num; return r; }
            if (!strcmp(n->op, "*")) { r.num = a.num * b.num; return r; }
            if (!strcmp(n->op, "/")) { r.num = a.num / b.num; return r; }
            int eq = !strcmp(n->op, "is") || !strcmp(n->op, "==");
            int ne = !strcmp(n->op, "is not") || !strcmp(n->op, "!=");
            if (eq) { int same = (a.is_str && b.is_str) ? !strcmp(a.str, b.str) : a.num == b.num; r.is_str = 0; r.num = (double)same; return r; }
            if (ne) { int same = (a.is_str && b.is_str) ? !strcmp(a.str, b.str) : a.num == b.num; r.is_str = 0; r.num = (double)!same; return r; }
            if (!strcmp(n->op, "<")) { r.is_str = 0; r.num = (double)(a.num < b.num); return r; }
            if (!strcmp(n->op, ">")) { r.is_str = 0; r.num = (double)(a.num > b.num); return r; }
            if (!strcmp(n->op, "<=")) { r.is_str = 0; r.num = (double)(a.num <= b.num); return r; }
            if (!strcmp(n->op, ">=")) { r.is_str = 0; r.num = (double)(a.num >= b.num); return r; }
            fprintf(stderr, "chill: bad op %s\n", n->op); exit(1);
        }
        case EX_UNI: {
            Value a = eval_node(n->r);
            if (!strcmp(n->op, "-")) { r.num = -a.num; return r; }
            if (!strcmp(n->op, "!")) { int t = (a.is_str ? a.str[0] != 0 : a.num != 0); r.is_str = 0; r.num = (double)!t; return r; }
            exit(1);
        }
    }
    return r;
}
static int truthy(Value v) { return v.is_str ? v.str[0] != 0 : v.num != 0; }

static void call_func(const char *name, Value *args, int argc) {
    int fi = -1;
    for (int i = 0; i < gfunc_count; i++) if (!strcmp(gfuncname[i], name)) { fi = i; break; }
    if (fi < 0) { fprintf(stderr, "chill: unknown '%s'\n", name); exit(1); }
    if (gfuncpn[fi] != argc) { fprintf(stderr, "chill: %s wants %d args got %d\n", name, gfuncpn[fi], argc); exit(1); }
    int old = lcl_count;
    for (int i = 0; i < argc; i++) { Value *v = lfv(gfuncparams[fi][i]); v->is_str = args[i].is_str; v->num = args[i].num; strcpy(v->str, args[i].str); }
    exec(gfuncs[fi], gfunclen[fi]);
    lcl_count = old;
}

static void exec(Stmt *s, int len) {
    for (int i = 0; i < len; i++) {
        Stmt *x = &s[i];
        switch (x->k) {
            case ST_PRINT: { Value v = eval_node(x->ex); if (v.is_str) printf("%s", v.str); else printf("%g", v.num); printf("\n"); break; }
            case ST_ASSIGN: { Value v = eval_node(x->ex); Value *sv = findv(x->name); sv->is_str = v.is_str; sv->num = v.num; strcpy(sv->str, v.str); break; }
            case ST_IF: { if (truthy(eval_node(x->cond))) exec(x->ib, x->ilen); else if (x->eb) exec(x->eb, x->elen); break; }
            case ST_REPEAT: { int n = (int)eval_node(x->cnt).num; for (int j = 0; j < n; j++) exec(x->rb, x->rlen); break; }
            case ST_FUNC: {
                int fi = gfunc_count++; strcpy(gfuncname[fi], x->name); gfuncpn[fi] = x->pn;
                for (int j = 0; j < x->pn; j++) strcpy(gfuncparams[fi][j], x->params[j]);
                gfuncs[fi] = calloc(MAX_STMTS, sizeof(Stmt)); memcpy(gfuncs[fi], x->fb, x->flen * sizeof(Stmt)); gfunclen[fi] = x->flen;
                break; }
            case ST_CALL: { Value args[8]; for (int j = 0; j < x->cn; j++) args[j] = eval_node(x->cargs[j]); call_func(x->name, args, x->cn); break; }
            case ST_INPUT: { printf("%s ", x->prompt); char b[STR_MAX]; if (!fgets(b, sizeof(b), stdin)) { b[0] = 0; } size_t l = strlen(b); if (l && b[l - 1] == '\n') b[l - 1] = 0; Value *sv = findv(x->name); sv->is_str = 1; strcpy(sv->str, b); break; }
            case ST_LIST_SET: {
                List *l = findlist(x->lname);
                Value v = eval_node(x->ex);
                if (x->lidx) {
                    Value idxv = eval_node(x->lidx); int idx = (int)idxv.num;
                    if (idx < 0) idx = 0;
                    if (idx >= LIST_SIZE) idx = LIST_SIZE - 1;
                    while (l->len <= idx) { l->items[l->len].is_str = 0; l->items[l->len].num = 0; l->items[l->len].str[0] = 0; l->len++; }
                    l->items[idx] = v; if (idx + 1 > l->len) l->len = idx + 1;
                } else {
                    if (l->len < LIST_SIZE) l->items[l->len++] = v;
                }
                break; }
            case ST_SYSTEM: {
                Value v = eval_node(x->sys_expr);
                char cmd[STR_MAX * 4];
                if (v.is_str) strcpy(cmd, v.str); else sprintf(cmd, "%g", v.num);
                system(cmd);
                break; }
            case ST_FILE_WRITE: {
                Value pv = eval_node(x->w_path), cv = eval_node(x->w_content);
                char path[STR_MAX * 2]; if (pv.is_str) strcpy(path, pv.str); else sprintf(path, "%g", pv.num);
                FILE *f = fopen(path, "w");
                if (f) {
                    if (cv.is_str) fprintf(f, "%s", cv.str); else fprintf(f, "%g", cv.num);
                    fclose(f);
                } else { fprintf(stderr, "chill: cannot write %s\n", path); }
                break; }
            case ST_FILE_READ: {
                Value pv = eval_node(x->r_path);
                char path[STR_MAX * 2]; if (pv.is_str) strcpy(path, pv.str); else sprintf(path, "%g", pv.num);
                FILE *f = fopen(path, "r");
                if (f) { char b[STR_MAX * 4]; size_t rd = fread(b, 1, sizeof(b) - 1, f); b[rd] = 0; fclose(f); Value *sv = findv(x->fvar); sv->is_str = 1; strcpy(sv->str, b); }
                else { fprintf(stderr, "chill: cannot read %s\n", path); }
                break; }
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: chill file.chill\n"); return 1; }
    FILE *f = fopen(argv[1], "r"); if (!f) { fprintf(stderr, "chill: cannot open %s\n", argv[1]); return 1; }
    /* read whole file (works with pipes/stdin too) */
    size_t cap = 4096, len = 0;
    src = malloc(cap);
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (len + 1 >= cap) { cap *= 2; src = realloc(src, cap); }
        src[len++] = (char)c;
    }
    src[len] = 0;
    fclose(f);
    tok();
    Stmt *program = calloc(MAX_STMTS, sizeof(Stmt)); int plen = pr_block(program, 0);
    exec(program, plen);
    return 0;
}
