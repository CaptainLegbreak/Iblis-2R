#include <string.h>
struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

struct IMessage_140C54700
{
    virtual void Destroy(int nFlags);
};

#include <new>
struct HasBits_140C54700
{
    unsigned int aBits[1];                      // 0x00

    HasBits_140C54700() { memset(aBits, 0, sizeof(aBits)); }
};

struct Element_140C38D90
{
    Element_140C38D90() : pVtbl(g_00000001417CBD98), p08(0)
    {
        memset(&n14, 0, 8);
    }
    void SetValue(int nValue)
    {
        tHasBits.aBits[0] |= 1;
        n18 = nValue;
    }
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    HasBits_140C54700 tHasBits;                 // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
};

struct Array_140C38D90
{
    Element_140C38D90* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000140C38D90
    Element_140C38D90* Add()
    {
        Reserve(nCount + 1);
        return new (&pData[nCount++]) Element_140C38D90;
    }

    Array_140C38D90()
    {
        pData = 0;
        nCount = 0;
        nCapacity = 0;
        bNotOwned = 0;
    }
    ~Array_140C38D90()
    {
        Element_140C38D90* pOld = pData;
        Element_140C38D90* pEnd = pOld + nCount;
        for (Element_140C38D90* p = pOld; p != pEnd; ++p)
            ((IMessage_140C54700*)p)->Destroy(0);
        if (!bNotOwned)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pOld);
        }
    }
};

struct Source_140C54700
{
    char pad00[0x18];
    int nValue;                                 // 0x18
};
struct Sink_140C54700
{
    char pad00[0xF0];
};
void sub_0000000140C47900(Sink_140C54700* pSink, Array_140C38D90* pArray);   // 0x0000000140C47900

struct Self_140C54700
{
    char* pBase;                                // 0x00
    char pad08[0x20 - 0x08];
    bool bSent;                                 // 0x20
};

// 0x0000000140C54700
void sub_0000000140C54700(Self_140C54700* pSelf, void* pUnused, Source_140C54700* pSource)
{
    Array_140C38D90 tArray;
    tArray.Add()->SetValue(pSource->nValue);
    sub_0000000140C47900((Sink_140C54700*)(pSelf->pBase + 0xF0), &tArray);
    pSelf->bSent = true;
}
