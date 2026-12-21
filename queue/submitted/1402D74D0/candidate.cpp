#include "D2Assert.h"
// 0x00000001402D74D0
unsigned char sub_00000001402D74D0(unsigned char kind, const unsigned char* p)
{
    D2_ASSERT(kind < 16);
    switch (kind)
    {
    case 1:
        return p[2];
    case 2:
        return p[3];
    case 3:
        return p[0];
    case 4:
        return p[1];
    case 8:
        return p[4];
    case 9:
        return p[5];
    default:
        D2_ASSERT(false);
        return 0;
    }
}
