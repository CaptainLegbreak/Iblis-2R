// iblis: std:c++17
// Copy assignment of a record: an id, three strings, two numbers, two type-erased callables in small buffers and a trailing callable.
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct Param2_1400648B0 { unsigned long long value; };

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Layout_14006E5A0
{
    unsigned long long nSize;       // 0x00
    unsigned long long nAlign;      // 0x08
    bool bInline;                   // 0x10
};

// The type-erased object held in a callable's storage.
class Target_14006E5A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetLayout(Layout_14006E5A0* pLayout);   // +0x10
    virtual void Slot3();
    virtual void CopyTo(void* pMemory);                  // +0x20
};

// Storage of 0x28 bytes: holds the object itself, or a pointer to it on the heap with the low bit set.
struct Storage_14006E5A0
{
    unsigned long long aWords[5];

};

// Copies the object held in pSource into the empty storage pDest (0x14006E5A0, inlined by LTCG).
__forceinline void CopyStorage(Storage_14006E5A0* pDest, const Storage_14006E5A0* pSource)
{
    Target_14006E5A0* pTarget = (*(const unsigned char*)pSource & 1)
        ? (Target_14006E5A0*)(pSource->aWords[0] & ~1ULL) : (Target_14006E5A0*)pSource;
    if (!pTarget)
        return;
    Layout_14006E5A0 tLayout;
    pTarget->GetLayout(&tLayout);
    unsigned long long nSize = tLayout.nSize;
    void* pMemory;
    if (tLayout.bInline && nSize <= 0x28 && tLayout.nAlign <= 8)
    {
        pMemory = pDest;
    }
    else
    {
        pMemory = sub_0000000140B3AC60()->Allocate(nSize, 0x10);
        if (pMemory != pDest)
            pDest->aWords[0] = (unsigned long long)pMemory | 1;
    }
    pTarget->CopyTo(pMemory);
}

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pValue);   // 0x000000014005EF70
// The same object's first slot, its deleting destructor.
struct IP { virtual void Destroy(int nFlags); };

// Destroys what a storage holds.
__forceinline void Clear(Storage_14006E5A0* p)
{
    Target_14006E5A0* pTarget = (*(const unsigned char*)p & 1) ? (Target_14006E5A0*)(p->aWords[0] & ~1ULL) : (Target_14006E5A0*)p;
    if (!pTarget)
        return;
    ((IP*)pTarget)->Destroy(0);
    sub_000000014005EF70((Tagged14005F1C0*)p);
}


Storage_14006E5A0* sub_00000001404A1050(Storage_14006E5A0* pTo, const Storage_14006E5A0* pFrom);   // 0x00000001404A1050

__forceinline void AssignStorage(Storage_14006E5A0* pTo, const Storage_14006E5A0* pFrom)
{
    if (pFrom != pTo)
    {
        Clear(pTo);
        CopyStorage(pTo, pFrom);
    }
}

// A string with its small buffer.
struct Text_140A9F9F0
{
    String_1400357E0 tString;       // 0x00
    char aLocal[0x10];              // 0x18
    void operator=(const Text_140A9F9F0& tOther) { (&(&tString)->assign(tOther.tString.pData, { tOther.tString.nSize })); }
};

struct Record_140A9F9F0
{
    unsigned long long nId;         // 0x00
    int nType;                      // 0x08
    Text_140A9F9F0 aText[3];        // 0x10
    int n88;                        // 0x88
    int n8C;                        // 0x8C
    Storage_14006E5A0 t90;          // 0x90
    Storage_14006E5A0 tB8;          // 0xB8
    Storage_14006E5A0 tE0;          // 0xE0
};

// 0x0000000140A9F9F0
Record_140A9F9F0* sub_0000000140A9F9F0(Record_140A9F9F0* pTo, const Record_140A9F9F0* pFrom)
{
    pTo->nId = pFrom->nId;
    pTo->nType = pFrom->nType;
    pTo->aText[0] = pFrom->aText[0];
    pTo->aText[1] = pFrom->aText[1];
    pTo->aText[2] = pFrom->aText[2];
    pTo->n88 = pFrom->n88;
    pTo->n8C = pFrom->n8C;
    AssignStorage(&pTo->t90, &pFrom->t90);
    AssignStorage(&pTo->tB8, &pFrom->tB8);
    sub_00000001404A1050(&pTo->tE0, &pFrom->tE0);
    return pTo;
}
// attempt 2
