#include "pharmatech.h"
#include <direct.h>   // for _mkdir on Windows

/* simple cross-platform (C) replacements for convenience */

void flush_stdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void read_line(const char *prompt, char *buffer, int size) {
    if (prompt) {
        printf("%s", prompt);
    }
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') buffer[len-1] = '\0';
    } else {
        buffer[0] = '\0';
    }
}

/* case-insensitive compare using tolower */
int stricmp_nocase(const char *a, const char *b) {
    while (*a && *b) {
        char ca = *a;
        char cb = *b;
        if (ca >= 'A' && ca <= 'Z') ca = ca - 'A' + 'a';
        if (cb >= 'A' && cb <= 'Z') cb = cb - 'A' + 'a';
        if (ca != cb) return (int)(unsigned char)ca - (int)(unsigned char)cb;
        a++; b++;
    }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

void print_line() {
    printf("------------------------------------------------------------\n");
}

/* ensure data directory exists */
void ensure_data_dir() {
    /* create data directory if not exists */
#ifdef _WIN32
    _mkdir("data");
#else
    _mkdir("data", 0755);
#endif
}

/* current datetime string */
char* current_datetime_str(char *out_buf, int bufsize) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(out_buf, bufsize, "%02d-%02d-%04d %02d:%02d:%02d",
             tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900,
             tm.tm_hour, tm.tm_min, tm.tm_sec);
    return out_buf;
}
