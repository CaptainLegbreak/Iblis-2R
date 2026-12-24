// The destructor of an object that owns a row of callables, two shared references, two registered items and a hash
// map: the members go last first.
#include <intrin.h>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Handler_140765AB0
{
    virtual void Destroy(int nFlags);
};

struct Function_140765AB0
{
    unsigned long long nTag;                    // 0x00
    void* aCapture[4];                          // 0x08

    __forceinline ~Function_140765AB0()
    {
        Handler_140765AB0* pHandler = (*(const unsigned char*)&nTag & 1) ? (Handler_140765AB0*)(nTag & ~1ULL) : (Handler_140765AB0*)this;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct RefCount_1401742E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

struct SharedPtr_140078490
{
    void* pObject;                              // 0x00
    RefCount_1401742E0* pRep;                   // 0x08

    ~SharedPtr_140078490()
    {
        RefCount_1401742E0* pCount = pRep;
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

struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60

struct Item_1412EC470
{
    void* p00;
    void* pRep;                                 // 0x08

    ~Item_1412EC470() { sub_0000000141298C60(reinterpret_cast<Owner_0000000141298C60*>(this)); }
};

struct Map_140B8F7D0;
void sub_0000000140B8F7D0(Map_140B8F7D0* pMap);   // 0x0000000140B8F7D0

struct HashMap_1412EC470
{
    unsigned long long nBuckets;                // 0x00
    void* ppBuckets;                            // 0x08

    ~HashMap_1412EC470() { sub_0000000140B8F7D0(reinterpret_cast<Map_140B8F7D0*>(this)); }
};

struct Object_1412EC470
{
    Function_140765AB0 tCallback00;             // 0x00
    Function_140765AB0 tCallback28;             // 0x28
    Function_140765AB0 tCallback50;             // 0x50
    Function_140765AB0 tCallback78;             // 0x78
    Function_140765AB0 tCallbackA0;             // 0xA0
    Function_140765AB0 tCallbackC8;             // 0xC8
    SharedPtr_140078490 tShared;                // 0xF0
    char unk0x100[8];
    Item_1412EC470 tItem108;                    // 0x108
    Item_1412EC470 tItem118;                    // 0x118
    SharedPtr_140078490 tShared128;             // 0x128
    HashMap_1412EC470 tMap;                     // 0x138

    ~Object_1412EC470();
};

// 0x00000001412EC470
Object_1412EC470::~Object_1412EC470()
{
}
