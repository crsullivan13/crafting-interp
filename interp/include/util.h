#ifndef UTIL_H
#define UTIL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline char* substr(const char* start, const char* end) {
    size_t len = end - start;
    char* sub;

    if  ( !start || !end || start > end ) {
        sub = NULL;
    } else {
        sub = malloc(sizeof(char) * (len + 1));
        strncpy(sub, start, len);
        sub[len] = '\0';
    }

    //printf("SUBSTR: %s\n", sub);

    return sub;
}

static inline void report(int line, const char* where, const char* message) {
    fprintf(stderr, "[line %d] ERROR%s: %s\n", line, where, message);
}

static inline void error(int line, const char* message) {
    report(line, "", message);
}

#endif