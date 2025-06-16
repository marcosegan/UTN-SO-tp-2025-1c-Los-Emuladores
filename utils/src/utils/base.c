#include "base.h"

t_log *logger;

void logger_perror(const char *s)
{
    log_error(logger, "%s: %s", s, strerror(errno));
}

void *malloc_o_abort(size_t size){
    void *ptr = malloc(size);
    if (!ptr) {
        log_error(logger, "malloc(size=%lu): %s", size, strerror(errno));
        abort();
    }
    return ptr;
}

void *calloc_o_abort(size_t nmemb, size_t size) {
    void *ptr = calloc(nmemb, size);
    if (!ptr) {
        log_error(logger, "calloc(nmemb=%lu, size=%lu): %s", nmemb, size, strerror(errno));
        abort();
    }
    return ptr;
}

void *realloc_o_abort(void *ptr, size_t size){
    void *nuevo = realloc(ptr, size);
    if (!nuevo) {
        log_error(logger, "realloc(size=%lu): %s", size, strerror(errno));
        abort();
    }
    return nuevo;
}
