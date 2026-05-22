#include "absm.h"
#include <stdio.h>

int main() {
    ABSMB buf;
    absmInit(&buf);
    size_t current_usage = 800; // 예시: 현재 사용량
    absmAdjust(&buf, current_usage, 95, 40, "4M");      // 데스크톱/서버 환경
    absmAdjust(&buf, current_usage, 99, 30, "1M");      // 임베디드 시스템 환경
    absmAdjust(&buf, current_usage, 90, 50, "256K");    // IoT/모바일 환경
    absmFree(&buf);
    return 0;
}
