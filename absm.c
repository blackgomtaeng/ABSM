#include "absm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_BUFFER_SIZE 1024
#define MIN_BUFFER_SIZE 256

size_t parse_size(const char *size_str)     // 단위 문자열을 바이트로 변환
{
    size_t value = 0;
    char unit;
    sscanf(size_str, "%zu%c", &value, &unit);

    switch(unit) 
    {
        case 'K': return value * 1024ULL;
        case 'M': return value * 1024ULL * 1024ULL;
        case 'G': return value * 1024ULL * 1024ULL * 1024ULL;
        case 'T': return value * 1024ULL * 1024ULL * 1024ULL * 1024ULL;
        case 'P': return value * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL;
        case 'E': return value * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL;
        case 'Z': return value * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL;
        case 'Y': return value * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL * 1024ULL;
        default: return value; // 단위 없으면 그냥 숫자
    }
}

int absmInit(ABSMB *buf) 
{
    buf->data = malloc(DEFAULT_BUFFER_SIZE);
    if (buf->data == NULL) 
    {
        fprintf(stderr, "Buffer allocation failed\n");
        return -1;
    }
    buf->size = DEFAULT_BUFFER_SIZE;
    return 0;
}

int absmAdjust(ABSMB *buf, size_t required_size, int expand_percent, int shrink_percent, const char *max_size_str) 
{
    size_t max_size = parse_size(max_size_str);

    if (required_size >= (buf->size * expand_percent / 100))        // 확장 조건
    {
        size_t new_size = buf->size * 2;
        if (new_size > max_size) new_size = max_size;

        char *new_data = realloc(buf->data, new_size);
        if (new_data == NULL) 
        {
            fprintf(stderr, "Buffer expansion failed\n");
            return -1;
        }
        buf->data = new_data;
        buf->size = new_size;
    }
    else if (required_size < (buf->size * shrink_percent / 100) && buf->size > MIN_BUFFER_SIZE)         // 축소 조건
    {
        size_t new_size = buf->size / 2;
        if (new_size < MIN_BUFFER_SIZE) new_size = MIN_BUFFER_SIZE;

        char *new_data = realloc(buf->data, new_size);
        if (new_data == NULL) 
        {
            fprintf(stderr, "Buffer shrink failed\n");
            return -1;
        }
        buf->data = new_data;
        buf->size = new_size;
    }
    return 0;
}

void absmFree(ABSMB *buf) 
{
    if (buf->data != NULL) 
    {
        free(buf->data);
        buf->data = NULL;
        buf->size = 0;
    }
}
