// iblis: std:c++17
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Member_14013FF20
{
    void* aData[0x30 / 8];

    Member_14013FF20(const Member_14013FF20& other);   // 0x000000014013FF20
};
struct Payload_1413832F0
{
    void* aData[0x10 / 8];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FEE90[];   // 0x00000001417FEE90

// The bound arguments: a value, a flag, the payload, the text and the member.
struct Bound_14136BCE0
{
    void* p0;                               // 0x00
    bool b8;                                // 0x08
    Payload_1413832F0 tPayload10;           // 0x10
    char unk0x20[0x18];
    unsigned long long aText38[5];          // 0x38  string: data 0x00, length 0x08
    Member_14013FF20 tMember60;             // 0x60

    ~Bound_14136BCE0();   // 0x000000014136AC40
};

struct Event_14136BCE0
{
    void** pVTable;                         // 0x00
    Bound_14136BCE0 tBound;                 // 0x08
};

__forceinline void CopyBound_14136BCE0(Bound_14136BCE0* pTo, const Bound_14136BCE0* pFrom)
{
    pTo->p0 = pFrom->p0;
    pTo->b8 = pFrom->b8;
    new (&pTo->tPayload10) Payload_1413832F0(pFrom->tPayload10);
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(pTo->aText38), reinterpret_cast<const char*>((const void*)pFrom->aText38[0]), pFrom->aText38[1]);
    new (&pTo->tMember60) Member_14013FF20(pFrom->tMember60);
}

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Callback_14136BCE0
{
    unsigned long long aWords[5];

    Callback_14136BCE0(Bound_14136BCE0 tBound);
};

// Stores the bound call on the heap (0x98 bytes, 16-aligned) and tags the pointer; the argument is destroyed after.
// 0x000000014136BCE0
Callback_14136BCE0::Callback_14136BCE0(Bound_14136BCE0 tBound)
{
    aWords[0] = 1;
    Event_14136BCE0* pEvent = (Event_14136BCE0*)sub_0000000140BB4BD0()->Allocate(sizeof(Event_14136BCE0), 16);
    if ((void*)pEvent != this)
        aWords[0] = (unsigned long long)pEvent | 1;
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14136BCE0(&pEvent->tBound, &tBound);
    pEvent->pVTable = (void**)((char*)g_00000001417FEE90);
}
