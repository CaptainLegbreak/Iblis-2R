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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

class RefCount_0000000140847080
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Array_140069CC0;
void sub_0000000140069CC0(Array_140069CC0* pArray);   // 0x0000000140069CC0

struct Held_140064BE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

struct Entry_14130D120
{
    char aData[0x68];
};
void sub_0000000141313C50(Entry_14130D120* pElement);   // 0x0000000141313C50

struct Array_14138DF20
{
    Entry_14130D120* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
};
void sub_000000014138DF20(Array_14138DF20* pArray);   // 0x000000014138DF20

// A tagged small-buffer slot: the held object is inline, or on the heap when bit 0 is set.
struct Function_14138D370
{
    Tagged14005F1C0 tTagged;      // 0x00
    char aStorage[0x20];          // 0x08

    ~Function_14138D370()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct SharedPtr_14138D370
{
    ~SharedPtr_14138D370()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

struct String_14138D370
{
    ~String_14138D370()
    {
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }

    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
};

struct Array_14138D370 : Array_14138DF20
{
    ~Array_14138D370() { sub_000000014138DF20(this); }
};

struct Member_14138D370
{
    ~Member_14138D370() { sub_0000000140069CC0((Array_140069CC0*)this); }
    char aData[0x18];
};

struct Object_14138D370
{
    void** volatile pVtbl;          // 0x00
    String_14138D370 tName;         // 0x08
    char pad20[0x10];               // 0x20
    SharedPtr_14138D370 tShared;    // 0x30
    char pad40[8];                  // 0x40
    Array_14138D370 tEntries;       // 0x48
    Function_14138D370 tFirst;      // 0x60
    Function_14138D370 tSecond;     // 0x88
    char padB0[0x0D];               // 0xB0
    bool bActive;                   // 0xBD
    char padBE[2];                  // 0xBE
    Member_14138D370 tMember;       // 0xC0

    ~Object_14138D370();
};

extern void* g_00000001417F7110[];   // 0x00000001417F7110

inline Object_14138D370::~Object_14138D370()
{
    pVtbl = g_00000001417F7110;
    bActive = false;
    while (tEntries.nSize)
    {
        --tEntries.nSize;
        sub_0000000141313C50(&tEntries.pData[tEntries.nSize]);
    }
}

// 0x000000014138D370
void sub_000000014138D370(Object_14138D370* pThis)
{
    pThis->~Object_14138D370();
}
