// Makes a serializer with three 64 KB buffers.
#include <new>
#include <emmintrin.h>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
struct DefaultAllocator { const void* pVtbl; };
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Array_1401048D0;
struct ByteArray_0000000140104860;
void* sub_00000001401048D0(Array_1401048D0* pArray, unsigned long long nRequired);   // 0x00000001401048D0
void sub_0000000140104860(ByteArray_0000000140104860* pArray, unsigned char* pDest);   // 0x0000000140104860
extern void* g_00000001417C6118[];   // 0x00000001417C6118
extern void* g_0000000141F66230;   // 0x0000000141F66230

struct Bytes_141148E40
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Init()
    {
        pData = nullptr;
        nSize = 0;
        *(&nSize + 1) = 0;
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nCapacity < nRequired)
        {
            unsigned char* pNew = (unsigned char*)sub_00000001401048D0((Array_1401048D0*)this, nRequired);
            sub_0000000140104860((ByteArray_0000000140104860*)this, pNew);
            bNotOwned = 0;
            pData = pNew;
        }
    }
};
struct Serializer_141148E40
{
    void** pVtbl;                           // 0x00
    int n08;                                // 0x08
    Bytes_141148E40 t10;                    // 0x10
    Bytes_141148E40 t28;                    // 0x28
    Bytes_141148E40 t40;                    // 0x40
    void* p58;                              // 0x58
    Bytes_141148E40 t60;                    // 0x60
    char unk0x78[0x10];
    bool b88;                               // 0x88
    char unk0x89[0x7];
    unsigned long long a90[2];              // 0x90
    char unk0xA0[0x18];
    Bytes_141148E40 tB8;                    // 0xB8

    __forceinline Serializer_141148E40()
    {
        pVtbl = g_00000001417C6118;
        p58 = g_0000000141F66230;
        n08 = 0;
        t10.Init();
        t28.Init();
        t40.Init();
        t60.Init();
        b88 = false;
        tB8.Init();
        _mm_storeu_ps((float*)a90, _mm_setzero_ps());
        t10.Reserve(0x10000);
        t28.Reserve(0x10000);
        t40.Reserve(0x10000);
    }
};

// 0x0000000141148E40
Serializer_141148E40* sub_0000000141148E40()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(Serializer_141148E40), 16);
    Serializer_141148E40* pNew = nullptr;
    if (pMemory)
        pNew = new (pMemory) Serializer_141148E40;
    return pNew;
}
