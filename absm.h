#ifndef ABSM_H
#define ABSM_H

#include <stddef.h>

typedef struct      // 버퍼 구조체
{
    char *data;
    size_t size;
} ABSMB;

int absmInit(ABSMB *buf);    // 초기화
int absmAdjust(ABSMB *buf, size_t required_size, int expand_percent, int shrink_percent, const char *max_size_str);  // 자동 조율 (퍼센트 기반, 단위 문자열 지원: K, M, G, T, P, E, Z, Y)
void absmFree(ABSMB *buf);       // 해제

#endif
