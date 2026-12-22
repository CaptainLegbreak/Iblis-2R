#include <cstring>

struct D2Buffer1409A5470Strc
{
    unsigned long long nId;             // 0x00
    unsigned char aData[8];             // 0x08
};

struct D2Inner1409A5470Strc
{
    void* p0;                           // 0x00
    D2Buffer1409A5470Strc* pBuffer;     // 0x08
};

// Resets the 16-byte buffer of the object its second argument points to:
// the first word becomes 10, the data after it is cleared.
// 0x00000001409A5470
void sub_00000001409A5470(void* pUnused, D2Inner1409A5470Strc** ppInner)
{
    D2Buffer1409A5470Strc* pBuffer = (*ppInner)->pBuffer;
    pBuffer->nId = 10;
    memset(pBuffer->aData, 0, sizeof(pBuffer->aData));
}
