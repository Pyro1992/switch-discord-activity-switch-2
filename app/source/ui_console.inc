// Switch 2 (Pyro1992's port, 2026-12-20): the same UI on libnx's text console, as there is no SDL2 for libounce.
// Included by ui.c in place of the SDL code; the strings above are shared. 80 x 45 characters; the QR code is drawn
// with two characters per module (background colours), so a phone can scan it from the screen.
#include <switch.h>

size_t ui_text_fit(const char *s, int cols, bool at_space) {
    size_t i = 0, space = 0;
    int used = 0;
    while (s[i]) {
        unsigned char c = s[i];
        size_t n = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : (c >> 3) == 30 ? 4 : 1;
        for (size_t k = 1; k < n; k++)
            if (((unsigned char)s[i + k] & 0xC0) != 0x80) { n = 1; break; }
        uint32_t cp = n == 3 ? ((c & 0x0F) << 12) | ((s[i + 1] & 0x3F) << 6) | (s[i + 2] & 0x3F) : c;
        int w = n == 4 || (n == 3 && cp >= 0x1100) ? 2 : 1;
        if (used + w > cols) return at_space && space > i / 2 ? space : i;
        if (c == ' ') space = i;
        used += w;
        i += n;
    }
    return i;
}

bool ui_init(Lang lang) {
    g_lang = lang;
    consoleInit(NULL);
    return true;
}

void ui_exit(void) { consoleExit(NULL); }

bool ui_frame_begin(void) {
    printf("\x1b[2J\x1b[1;1H");
    return true;
}

void ui_frame_end(void) { consoleUpdate(NULL); }

static void con_footer(const char *s) {
    printf("\x1b[44;1H\x1b[90m");
    for (; *s; s++)
        if (*s != '[' && *s != ']') putchar(*s);
        else putchar(*s == '[' ? '(' : ')');
    printf("\x1b[0m");
}

static void con_title(const char *title) {
    printf("\x1b[1;36m %s\x1b[0m   \x1b[90mSwitch 2 (kaiHEN)\x1b[0m\n\n", title);
}

void ui_menu(const MenuModel *m) {
    con_title(tr(T_Title));
    if (m->update_tag) { printf(" \x1b[33m"); printf(tr(T_UpdateAvail), m->update_tag); printf("\x1b[0m\n"); }
    printf(" %-10s ", tr(T_Discord));
    if (m->logged_in) { printf(tr(T_LoggedInAs), m->user && *m->user ? m->user : "you"); printf("\n"); }
    else printf("\x1b[33m%s\x1b[0m\n", tr(T_NotLoggedIn));
    printf(" %-10s %s%s\x1b[0m\n", tr(T_Module), m->running ? "" : "\x1b[31m", tr(m->running ? T_Running : T_NotRunning));
    const char *st = m->status_state ? m->status_state : "";
    char now[256];
    const char *col = "";
    if (!m->set[Set_Enabled] || !strcmp(st, "off")) { snprintf(now, sizeof(now), "%s", tr(T_TurnedOff)); col = "\x1b[90m"; }
    else if (!strcmp(st, "live")) { snprintf(now, sizeof(now), tr(T_Live), m->status_text); col = "\x1b[32m"; }
    else if (!strcmp(st, "login")) { snprintf(now, sizeof(now), "%s", tr(T_NotLoggedIn)); col = "\x1b[33m"; }
    else { const char *t = m->status_text ? m->status_text : ""; snprintf(now, sizeof(now), "%.*s", (int)ui_text_fit(t, 64, false), t); if (!strcmp(st, "error")) col = "\x1b[31m"; }
    printf(" %-10s %s%s\x1b[0m\n\n", tr(T_Now), col, now);

    const bool on = m->set[Set_Enabled];
    printf("%s %s: %s\x1b[0m\n", m->sel == Item_Master ? "\x1b[47;30m>" : " ", tr(T_Master), tr(on ? T_On : T_Off));
    printf("   \x1b[90m%s\x1b[0m\n\n", tr(on ? T_MasterOnDesc : T_MasterOffDesc));
    printf(" \x1b[1m%s\x1b[0m\n", tr(T_WhatToShow));
    for (int i = Item_FirstToggle; i <= Item_LastToggle; i++)
        printf("%s %-34s %s\x1b[0m\n", m->sel == i ? "\x1b[47;30m>" : on ? " " : " \x1b[90m", tr_setting(i),
               tr(m->set[i] ? T_On : T_Off));
    printf("\n \x1b[1m%s\x1b[0m\n", tr(T_AccountTools));
    for (int i = Item_Login; i < Item_Count; i++) {
        char lbl[128];
        switch (i) {
        case Item_Login:
            if (m->logged_in) snprintf(lbl, sizeof(lbl), tr(T_Logout), m->user && *m->user ? m->user : "");
            else snprintf(lbl, sizeof(lbl), "%s", tr(T_Login));
            break;
        case Item_Test:  snprintf(lbl, sizeof(lbl), "%s", tr(T_Test)); break;
        case Item_Icons: snprintf(lbl, sizeof(lbl), "%s", tr(T_Icons)); break;
        case Item_Diag:  snprintf(lbl, sizeof(lbl), "%s", tr(T_Diag)); break;
        case Item_Update: snprintf(lbl, sizeof(lbl), "%s", "(no updates on Switch 2)"); break;
        default:         snprintf(lbl, sizeof(lbl), "%s", tr(T_Lang)); break;
        }
        printf("%s %s\x1b[0m\n", m->sel == i ? "\x1b[47;30m>" : " ", lbl);
    }
    printf("\x1b[42;1H");
    if (m->msg && *m->msg) {
        const char *mc = m->msg_tone == Tone_Good ? "\x1b[32m" : m->msg_tone == Tone_Warn ? "\x1b[33m"
                       : m->msg_tone == Tone_Bad ? "\x1b[31m" : "";
        printf(" %s%.*s\x1b[0m", mc, (int)ui_text_fit(m->msg, 78, false), m->msg);
    } else {
        const char *h = tr_help(m->sel);
        printf(" \x1b[90m%.*s\x1b[0m", (int)ui_text_fit(h, 78, false), h);
    }
    con_footer(tr(T_FooterMenu));
}

void ui_lines(const char *title, const char *const *lines, int n, const char *foot) {
    con_title(title);
    for (int i = 0; i < n && i < 38; i++) printf(" %s\x1b[0m\n", lines[i]);
    con_footer(foot);
}

void ui_login(const char *url, const uint8_t *qr, int size, const char *note) {
    con_title(tr(T_LoginTitle));
    printf(" %s\n   \x1b[90m%s\x1b[0m\n   %s\n   \x1b[1;36m%s\x1b[0m\n", tr(T_LoginStep1), tr(T_LoginStep1b), tr(T_LoginOr), url);
    printf(" %s\n %s\n\n", tr(T_LoginStep2), tr(T_LoginStep3));
    if (qr && size > 0 && size + 2 <= 34) {
        // a quiet zone of one module, white = light, black = dark: two characters per module
        for (int y = -1; y <= size; y++) {
            printf("   ");
            for (int x = -1; x <= size; x++) {
                const bool dark = y >= 0 && y < size && x >= 0 && x < size && qr[y * size + x];
                printf(dark ? "\x1b[40m  " : "\x1b[47m  ");
            }
            printf("\x1b[0m\n");
        }
    }
    if (note && *note) printf("\n \x1b[33m%s\x1b[0m\n", note);
    con_footer(tr(T_FooterLogin));
}

void ui_screenshot(const char *path) { (void)path; }
