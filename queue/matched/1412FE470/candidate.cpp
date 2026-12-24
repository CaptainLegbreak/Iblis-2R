extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Array_140064770;
void sub_0000000140064770(Array_140064770* pArray);   // 0x0000000140064770

struct Held_14005FCE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

struct Entry_141287C40
{
    char aData[0x68];
};
void sub_000000014128D6C0(Entry_141287C40* pElement);   // 0x000000014128D6C0

struct Array_1412FF020
{
    Entry_141287C40* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
};
void sub_00000001412FF020(Array_1412FF020* pArray);   // 0x00000001412FF020

// A tagged small-buffer slot: the held object is inline, or on the heap when bit 0 is set.
struct Function_1412FE470
{
    Tagged14005F1C0 tTagged;      // 0x00
    char aStorage[0x20];          // 0x08

    ~Function_1412FE470()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct SharedPtr_1412FE470
{
    ~SharedPtr_1412FE470()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

struct String_1412FE470
{
    ~String_1412FE470()
    {
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }

    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
};

struct Array_1412FE470 : Array_1412FF020
{
    ~Array_1412FE470() { sub_00000001412FF020(this); }
};

struct Member_1412FE470
{
    ~Member_1412FE470() { sub_0000000140064770((Array_140064770*)this); }
    char aData[0x18];
};

struct Object_1412FE470
{
    void** volatile pVtbl;          // 0x00
    String_1412FE470 tName;         // 0x08
    char pad20[0x10];               // 0x20
    SharedPtr_1412FE470 tShared;    // 0x30
    char pad40[8];                  // 0x40
    Array_1412FE470 tEntries;       // 0x48
    Function_1412FE470 tFirst;      // 0x60
    Function_1412FE470 tSecond;     // 0x88
    char padB0[0x0D];               // 0xB0
    bool bActive;                   // 0xBD
    char padBE[2];                  // 0xBE
    Member_1412FE470 tMember;       // 0xC0

    ~Object_1412FE470();
};

extern void* g_0000000141709BA0[];   // 0x0000000141709BA0

inline Object_1412FE470::~Object_1412FE470()
{
    pVtbl = g_0000000141709BA0;
    bActive = false;
    while (tEntries.nSize)
    {
        --tEntries.nSize;
        sub_000000014128D6C0(&tEntries.pData[tEntries.nSize]);
    }
}

// 0x00000001412FE470
void sub_00000001412FE470(Object_1412FE470* pThis)
{
    pThis->~Object_1412FE470();
}
