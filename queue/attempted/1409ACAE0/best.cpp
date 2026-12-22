// Resets an animation/physics binding: releases its two middleware objects and frees its two buffers, then puts
// every field back to its default, the transform block to an invalid id and three identity 3x4 matrices.
#include <xmmintrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140E0AF10(void* pObject);   // 0x0000000140E0AF10
void sub_0000000140E0E5E0(void* pObject);   // 0x0000000140E0E5E0
// iblis: differs middleware release functions, called with the object only

extern const __m128 g_00000001416A9500;   // 0x00000001416A9500
extern const __m128 g_00000001416A9510;   // 0x00000001416A9510
extern const __m128 g_00000001416A9520;   // 0x00000001416A9520

struct Matrix34_1409ACAE0
{
    __m128 r[3];

    Matrix34_1409ACAE0()
    {
        r[0] = g_00000001416A9500;
        r[1] = g_00000001416A9510;
        r[2] = g_00000001416A9520;
    }
};

struct Transforms_1409ACAE0
{
    long long nId;                          // 0x00
    long long n08;                          // 0x08
    Matrix34_1409ACAE0 tFirst;              // 0x10
    Matrix34_1409ACAE0 tSecond;             // 0x40
    Matrix34_1409ACAE0 tThird;              // 0x70

    Transforms_1409ACAE0() : nId(-1) {}
};

struct Binding_1409ACAE0
{
    int n00;                                // 0x00
    char pad04[4];
    void* pSecond;                          // 0x08
    void* pFirst;                           // 0x10
    void* p18;                              // 0x18
    void* pBuffer;                          // 0x20
    void* pBuffer2;                         // 0x28
    Transforms_1409ACAE0 tTransforms;       // 0x30
    void* pD0;                              // 0xD0
    int nD8;                                // 0xD8
    bool bDC;                               // 0xDC

    void Reset();
};

// 0x00000001409ACAE0
void Binding_1409ACAE0::Reset()
{
    if (pFirst)
    {
        sub_0000000140E0AF10(pFirst);
        pFirst = nullptr;
    }
    if (pSecond)
    {
        sub_0000000140E0E5E0(pSecond);
        pSecond = nullptr;
    }
    if (pBuffer)
        sub_0000000140BB4BD0()->Free(pBuffer);
    if (pBuffer2)
        sub_0000000140BB4BD0()->Free(pBuffer2);
    pBuffer = nullptr;
    pBuffer2 = nullptr;
    p18 = nullptr;
    n00 = 0;
    pD0 = nullptr;
    nD8 = 0;
    bDC = false;
    tTransforms = Transforms_1409ACAE0();
}
