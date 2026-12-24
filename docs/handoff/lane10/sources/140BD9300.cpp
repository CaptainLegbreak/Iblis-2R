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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8

struct IMessage_140BD9300
{
    virtual void Destroy(int nFlags);
};

#include <new>
struct HasBits_140BD9300
{
    unsigned int aBits[1];                      // 0x00

    HasBits_140BD9300() { memset(aBits, 0, sizeof(aBits)); }
};

struct Element_140BBDD60
{
    Element_140BBDD60() : pVtbl(g_00000001416DE3E8), p08(0)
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
    HasBits_140BD9300 tHasBits;                 // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
};

struct Array_140BBDD60
{
    Element_140BBDD60* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000140BBDD60
    Element_140BBDD60* Add()
    {
        Reserve(nCount + 1);
        return new (&pData[nCount++]) Element_140BBDD60;
    }

    Array_140BBDD60()
    {
        pData = 0;
        nCount = 0;
        nCapacity = 0;
        bNotOwned = 0;
    }
    ~Array_140BBDD60()
    {
        Element_140BBDD60* pOld = pData;
        Element_140BBDD60* pEnd = pOld + nCount;
        for (Element_140BBDD60* p = pOld; p != pEnd; ++p)
            ((IMessage_140BD9300*)p)->Destroy(0);
        if (!bNotOwned)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pOld);
        }
    }
};

struct Source_140BD9300
{
    char pad00[0x18];
    int nValue;                                 // 0x18
};
struct Sink_140BD9300
{
    char pad00[0xF0];
};
void sub_0000000140BCC4D0(Sink_140BD9300* pSink, Array_140BBDD60* pArray);   // 0x0000000140BCC4D0

struct Self_140BD9300
{
    char* pBase;                                // 0x00
    char pad08[0x20 - 0x08];
    bool bSent;                                 // 0x20
};

// 0x0000000140BD9300
void sub_0000000140BD9300(Self_140BD9300* pSelf, void* pUnused, Source_140BD9300* pSource)
{
    Array_140BBDD60 tArray;
    tArray.Add()->SetValue(pSource->nValue);
    sub_0000000140BCC4D0((Sink_140BD9300*)(pSelf->pBase + 0xF0), &tArray);
    pSelf->bSent = true;
}
