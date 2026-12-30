#include <intrin.h>
struct IAllocator_140ABD180
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void* g_000000014168A150[];   // 0x000000014168A150
extern void* g_000000014168AC08[];   // 0x000000014168AC08
struct Buffer_140ABD510;
void sub_0000000140ABD510(Buffer_140ABD510* pBuffer);   // 0x0000000140ABD510
struct Owner_140ACD8F0;
void sub_0000000140ACD8F0(Owner_140ACD8F0* pThis, unsigned int nKey);   // 0x0000000140ACD8F0
struct sub_0000000140B4D810_Object;
void sub_0000000140B4D8E0(sub_0000000140B4D810_Object* pObject);   // 0x0000000140B4D8E0

// A place in a ring of objects.
struct Link_140ABD180
{
    Link_140ABD180* pNext;                  // 0x00
    Link_140ABD180* pPrevious;              // 0x08

    void Unlink()
    {
        pPrevious->pNext = pNext;
        pNext->pPrevious = pPrevious;
    }
    void Reset()
    {
        pPrevious = this;
        pNext = this;
    }
};
struct Base_140ABD180
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    char* pContext;                         // 0x10
    char pad18[0x28];
    Link_140ABD180 tLink;                   // 0x40

    ~Base_140ABD180()
    {
        Link_140ABD180* const pLink = &tLink; pLink->Unlink();
        pVtbl = g_000000014168A150;
        pLink->Reset();
    }
};
struct Counted_140ABD180
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08
    volatile long nRefs;                    // 0x08
};
struct Ref_140ABD180
{
    Counted_140ABD180* p;                   // 0x00

    ~Ref_140ABD180()
    {
        Counted_140ABD180* const pOld = p;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            pOld->Destroy();
    }
};
struct Map_140ABD180
{
    unsigned int* pBuckets;                 // 0x00
    void* pEntries;                         // 0x08
    unsigned int* pNext;                    // 0x10
    IAllocator_140ABD180* pAllocator;       // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24

    void Clear()
    {
        if (pBuckets)
        {
            for (unsigned int i = 0; i < nBuckets; ++i)
                pBuckets[i] = 0xFFFFFFFF;
        }
        nCount = 0;
    }
    ~Map_140ABD180()
    {
        Clear();
        pAllocator->Free(pBuckets);
        pAllocator->Free(pEntries);
        pAllocator->Free(pNext);
    }
};
struct Stream_140ABD180
{
    IAllocator_140ABD180* pAllocator;       // 0x00
    char pad08[0x70];
    void* pData;                            // 0x78
    int n80;                                // 0x80
    int nSize;                              // 0x84
    char pad88[0x0C];
    int nState;                             // 0x94

    ~Stream_140ABD180()
    {
        nState = 0;
        sub_0000000140B4D8E0((sub_0000000140B4D810_Object*)this);
        if (pData)
        {
            pAllocator->Free(pData);
            pData = nullptr;
        }
        nSize = 0;
    }
};
struct Array_140ABD180
{
    IAllocator_140ABD180* pAllocator;       // 0x00
    void* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    ~Array_140ABD180() { pAllocator->Free(pData); }
};
struct Object_140ABD180 : Base_140ABD180
{
    char pad50[0x88];
    Ref_140ABD180 tRef;                     // 0xD8
    char padE0[0x18];
    Map_140ABD180 tMap;                     // 0xF8
    char pad120[0x10];
    Stream_140ABD180 tStream;               // 0x130
    Array_140ABD180 tFirst;                 // 0x1C8
    Array_140ABD180 tSecond;                // 0x1E0
    char pad1F8[0x24];
    unsigned int nKey;                      // 0x21C

    ~Object_140ABD180();
};

// 0x0000000140ABD180
Object_140ABD180::~Object_140ABD180()
{
    pVtbl = g_000000014168AC08;
    sub_0000000140ABD510((Buffer_140ABD510*)this);
    if (nKey)
        sub_0000000140ACD8F0((Owner_140ACD8F0*)(pContext + 0x460), nKey);
}
