extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct D2Inner1409A5440Strc
{
    void* p0;                           // 0x00
    void* pBuffer;                      // 0x08
};

// Clears the 0x180-byte buffer of the object its second argument points to.
// 0x00000001409A5440
void sub_00000001409A5440(void* pUnused, D2Inner1409A5440Strc** ppInner)
{
    memset((*ppInner)->pBuffer, 0, 0x180);
}
