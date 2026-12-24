
// 0x0000000140751710
#include <intrin.h>

char* sub_0000000140751710(char* pThis)
{
    return _InterlockedDecrement((volatile long*)(pThis + 8)) == 0 ? pThis : 0;
}
