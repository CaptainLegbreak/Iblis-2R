#include <cstring>

struct D2Buffer140932830Strc
{
    unsigned long long nId;             // 0x00
    unsigned char aData[8];             // 0x08
};

struct D2Inner140932830Strc
{
    void* p0;                           // 0x00
    D2Buffer140932830Strc* pBuffer;     // 0x08
};

// Resets the 16-byte buffer of the object its second argument points to:
// the first word becomes 10, the data after it is cleared.
// 0x0000000140932830
void sub_0000000140932830(void* pUnused, D2Inner140932830Strc** ppInner)
{
    D2Buffer140932830Strc* pBuffer = (*ppInner)->pBuffer;
    pBuffer->nId = 10;
    memset(pBuffer->aData, 0, sizeof(pBuffer->aData));
}
