// iblis: std:c++17
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Member_14011AB00
{
    void* aData[0x30 / 8];

    Member_14011AB00(const Member_14011AB00& other);   // 0x000000014011AB00
};
struct Payload_1412F4B00
{
    void* aData[0x10 / 8];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417119A0[];   // 0x00000001417119A0

// The bound arguments: a value, a flag, the payload, the text and the member.
struct Bound_1412DD480
{
    void* p0;                               // 0x00
    bool b8;                                // 0x08
    Payload_1412F4B00 tPayload10;           // 0x10
    char unk0x20[0x18];
    unsigned long long aText38[5];          // 0x38  string: data 0x00, length 0x08
    Member_14011AB00 tMember60;             // 0x60

    ~Bound_1412DD480();   // 0x00000001412DC280
};

struct Event_1412DD480
{
    void** pVTable;                         // 0x00
    Bound_1412DD480 tBound;                 // 0x08
};

__forceinline void CopyBound_1412DD480(Bound_1412DD480* pTo, const Bound_1412DD480* pFrom)
{
    pTo->p0 = pFrom->p0;
    pTo->b8 = pFrom->b8;
    new (&pTo->tPayload10) Payload_1412F4B00(pFrom->tPayload10);
    sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(pTo->aText38), reinterpret_cast<const char*>((const void*)pFrom->aText38[0]), pFrom->aText38[1]);
    new (&pTo->tMember60) Member_14011AB00(pFrom->tMember60);
}

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Callback_1412DD480
{
    unsigned long long aWords[5];

    Callback_1412DD480(Bound_1412DD480 tBound);
};

// Stores the bound call on the heap (0x98 bytes, 16-aligned) and tags the pointer; the argument is destroyed after.
// 0x00000001412DD480
Callback_1412DD480::Callback_1412DD480(Bound_1412DD480 tBound)
{
    aWords[0] = 1;
    Event_1412DD480* pEvent = (Event_1412DD480*)sub_0000000140B3AC60()->Allocate(sizeof(Event_1412DD480), 16);
    if ((void*)pEvent != this)
        aWords[0] = (unsigned long long)pEvent | 1;
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_1412DD480(&pEvent->tBound, &tBound);
    pEvent->pVTable = (void**)((char*)g_00000001417119A0);
}
