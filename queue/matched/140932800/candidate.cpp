
#include <cstring>

struct D2Inner140932800Strc
{
    void* p0;                           // 0x00
    void* pBuffer;                      // 0x08
};

// Clears the 0x180-byte buffer of the object its second argument points to.
// 0x0000000140932800
void sub_0000000140932800(void* pUnused, D2Inner140932800Strc** ppInner)
{
    memset((*ppInner)->pBuffer, 0, 0x180);
}
