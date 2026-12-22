// The destructor of an object that owns a row of callables, two shared references, two registered items and a hash
// map: the members go last first.
#include <intrin.h>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Handler_1407D6BD0
{
    virtual void Destroy(int nFlags);
};

struct Function_1407D6BD0
{
    unsigned long long nTag;                    // 0x00
    void* aCapture[4];                          // 0x08

    __forceinline ~Function_1407D6BD0()
    {
        Handler_1407D6BD0* pHandler = (*(const unsigned char*)&nTag & 1) ? (Handler_1407D6BD0*)(nTag & ~1ULL) : (Handler_1407D6BD0*)this;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct RefCount_1401B1C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

struct SharedPtr_1400872C0
{
    void* pObject;                              // 0x00
    RefCount_1401B1C30* pRep;                   // 0x08

    ~SharedPtr_1400872C0()
    {
        RefCount_1401B1C30* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210

struct Item_14137ACC0
{
    void* p00;
    void* pRep;                                 // 0x08

    ~Item_14137ACC0() { sub_000000014131F210(reinterpret_cast<Owner_000000014131F210*>(this)); }
};

struct Map_140C0A4A0;
void sub_0000000140C0A4A0(Map_140C0A4A0* pMap);   // 0x0000000140C0A4A0

struct HashMap_14137ACC0
{
    unsigned long long nBuckets;                // 0x00
    void* ppBuckets;                            // 0x08

    ~HashMap_14137ACC0() { sub_0000000140C0A4A0(reinterpret_cast<Map_140C0A4A0*>(this)); }
};

struct Object_14137ACC0
{
    Function_1407D6BD0 tCallback00;             // 0x00
    Function_1407D6BD0 tCallback28;             // 0x28
    Function_1407D6BD0 tCallback50;             // 0x50
    Function_1407D6BD0 tCallback78;             // 0x78
    Function_1407D6BD0 tCallbackA0;             // 0xA0
    Function_1407D6BD0 tCallbackC8;             // 0xC8
    SharedPtr_1400872C0 tShared;                // 0xF0
    char unk0x100[8];
    Item_14137ACC0 tItem108;                    // 0x108
    Item_14137ACC0 tItem118;                    // 0x118
    SharedPtr_1400872C0 tShared128;             // 0x128
    HashMap_14137ACC0 tMap;                     // 0x138

    ~Object_14137ACC0();
};

// 0x000000014137ACC0
Object_14137ACC0::~Object_14137ACC0()
{
}
