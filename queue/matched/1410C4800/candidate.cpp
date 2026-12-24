// Makes a serializer with three 64 KB buffers.
#include <new>
#include <emmintrin.h>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern const char g_000000014169B820[];   // 0x000000014169B820
struct DefaultAllocator { const void* pVtbl; };
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Array_1400E8220;
struct ByteArray_00000001400E81B0;
void* sub_00000001400E8220(Array_1400E8220* pArray, unsigned long long nRequired);   // 0x00000001400E8220
void sub_00000001400E81B0(ByteArray_00000001400E81B0* pArray, unsigned char* pDest);   // 0x00000001400E81B0
extern void* g_00000001416D8B08[];   // 0x00000001416D8B08
extern void* g_0000000141E76FC0;   // 0x0000000141E76FC0

struct Bytes_1410C4800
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
            unsigned char* pNew = (unsigned char*)sub_00000001400E8220((Array_1400E8220*)this, nRequired);
            sub_00000001400E81B0((ByteArray_00000001400E81B0*)this, pNew);
            bNotOwned = 0;
            pData = pNew;
        }
    }
};
struct Serializer_1410C4800
{
    void** pVtbl;                           // 0x00
    int n08;                                // 0x08
    Bytes_1410C4800 t10;                    // 0x10
    Bytes_1410C4800 t28;                    // 0x28
    Bytes_1410C4800 t40;                    // 0x40
    void* p58;                              // 0x58
    Bytes_1410C4800 t60;                    // 0x60
    char unk0x78[0x10];
    bool b88;                               // 0x88
    char unk0x89[0x7];
    unsigned long long a90[2];              // 0x90
    char unk0xA0[0x18];
    Bytes_1410C4800 tB8;                    // 0xB8

    __forceinline Serializer_1410C4800()
    {
        pVtbl = g_00000001416D8B08;
        p58 = g_0000000141E76FC0;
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

// 0x00000001410C4800
Serializer_1410C4800* sub_00000001410C4800()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(Serializer_1410C4800), 16);
    Serializer_1410C4800* pNew = nullptr;
    if (pMemory)
        pNew = new (pMemory) Serializer_1410C4800;
    return pNew;
}
