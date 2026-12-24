// iblis: std:c++17
struct Step_14007A5A0;
void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460

// A step that waits, by its id; it owns the callback under that id.
struct Handle_14007A460
{
    int nId;                                // 0x00

    __forceinline Handle_14007A460() : nId(0) {}
    __forceinline explicit Handle_14007A460(int n) : nId(n) {}
    __forceinline Handle_14007A460(Handle_14007A460&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
    __forceinline ~Handle_14007A460() { Reset(); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_000000014007A460(nOld);
    }
    __forceinline Handle_14007A460& operator=(Handle_14007A460&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_14007A460 TakeNext();
    __forceinline Handle_14007A460& Append(Handle_14007A460&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_14007A5A0
{
    char aCallback[0x28];                   // 0x00
    Handle_14007A460 tNext;                 // 0x28
};
__forceinline Handle_14007A460 Handle_14007A460::TakeNext()
{
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    if (!pEntry)
        return Handle_14007A460();
    Handle_14007A460 tNext(static_cast<Handle_14007A460&&>(pEntry->tNext));
    return Handle_14007A460(static_cast<Handle_14007A460&&>(tNext));
}
__forceinline Handle_14007A460& Handle_14007A460::Append(Handle_14007A460&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_14007A460&&>(tNew);
        return *this;
    }
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}


struct Object_1400771C0;
struct Deleter_1400771C0
{
    void operator()(Object_1400771C0* pObject) const;   // 0x00000001400771C0
};
struct Settings_077F30;
struct Owned_141D22448
{
    Settings_077F30* pObject;               // 0x00

    __forceinline void Reset()
    {
        Settings_077F30* pOld = pObject;
        pObject = nullptr;
        if (pOld)
            static_cast<Deleter_1400771C0*>(nullptr)->operator()(reinterpret_cast<Object_1400771C0*>(pOld));   // `this` is unused
    }
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct Handler_14065E1B0
{
    char unk0x00[0x18];
};
extern Handler_14065E1B0 g_00000001418FACC8[8];   // 0x00000001418FACC8
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern bool g_0000000141DEBB2F;   // 0x0000000141DEBB2F
void sub_0000000140072A90();   // 0x0000000140072A90
void sub_0000000140125CA0();   // 0x0000000140125CA0
void sub_0000000140133F80();   // 0x0000000140133F80
void sub_00000001401356F0(int nUnused, int nValue);   // 0x00000001401356F0
// iblis: differs this unit's own view of the types; same registers and sizes
void Release(Handler_14065E1B0* pHandler);   // 0x00000001405F4490
// iblis: differs this unit's own view of the types; same registers and sizes
struct EntryArray_14007FCD0;
void sub_000000014007FCD0(EntryArray_14007FCD0* pArray, void* pKey);   // 0x000000014007FCD0
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
struct Registry_1400BD800
{
    char unk0x0000[0xD20];
    bool bReady;                            // 0x0D20
    char unk0x0D21[0xDF70 - 0xD21];
    void* pDF70;                            // 0xDF70
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800

struct Link_1405895A0
{
    Link_1405895A0* pNext;                  // 0x00
    Link_1405895A0* pPrev;                  // 0x08
};

struct Target_1405895A0
{
    int n00;                                // 0x00
    short n04;                              // 0x04
    char unk0x06[0x42 - 0x06];
    short n42;                              // 0x42
};

struct Node_1405895A0
{
    char unk0x00[0x08];
    int nType;                              // 0x08
    char unk0x0C[0x1C - 0x0C];
    bool bActive;                           // 0x1C
    char unk0x1D[0x20 - 0x1D];
    void* p20;                              // 0x20
    Target_1405895A0* pTarget;              // 0x28
    char unk0x30[0x38 - 0x30];
    void* p38;                              // 0x38
    char unk0x40[0x48 - 0x40];
    Link_1405895A0 tLink;                   // 0x48
};

struct Owner_1405895A0
{
    char unk0x00[0x48];
    Link_1405895A0 tList;                   // 0x48
};

// The recorded body of the callee, here so that the compiler knows which registers it leaves alone.
// 0x00000001405895A0
static __declspec(noinline) void sub_00000001405895A0(Owner_1405895A0* pOwner, Node_1405895A0* pNode, bool bKeep)
{
    if (!bKeep)
    {
        switch (pNode->nType)
        {
        case 1:
        case 4:
            pNode->pTarget->n00 = 0;
            break;
        case 2:
            pNode->pTarget->n42 = 0;
            break;
        case 3:
            pNode->pTarget->n04 = 0;
            break;
        }
    }

    pNode->p20 = nullptr;
    pNode->bActive = false;
    pNode->p38 = nullptr;

    Link_1405895A0* pLink = &pNode->tLink;
    if (pLink->pNext)
    {
        pLink->pPrev->pNext = pLink->pNext;
        pLink->pNext->pPrev = pLink->pPrev;
    }
    pLink->pPrev = nullptr;
    pLink->pNext = nullptr;

    Link_1405895A0* pHead = &pOwner->tList;
    pLink->pPrev = pHead->pPrev;
    pLink->pNext = pHead;
    pHead->pPrev = pLink;
    pLink->pPrev->pNext = pLink;
}

struct Table
{
    char unk0x00[0x38];
    Link_1405895A0 tActive;                 // 0x38

    __forceinline void Clear()
    {
        while (tActive.pNext != &tActive)
            sub_00000001405895A0((Owner_1405895A0*)this, (Node_1405895A0*)((char*)tActive.pPrev - 0x48), true);
    }
};
extern Table* g_0000000141D26EF0;   // 0x0000000141D26EF0
extern Table* g_0000000141D26EF8;   // 0x0000000141D26EF8
extern Table* g_0000000141D26F10[16];   // 0x0000000141D26F10
extern int g_0000000141DCF2D0;   // 0x0000000141DCF2D0
extern int g_0000000141DCF2D8[];   // 0x0000000141DCF2D8
struct Handler_140C3B400
{
    int nId;                                // 0x00
    bool (*pfnCallback)();                  // 0x08
};
extern Handler_140C3B400 g_00000001418E5320[7];   // 0x00000001418E5320
void sub_000000014007AB40(int nId, bool (*pfnCallback)());   // 0x000000014007AB40
void sub_0000000140076790();   // 0x0000000140076790
extern int g_00000001418E43E4;   // 0x00000001418E43E4

struct Step_140075F20
{
    Handle_14007A460 sub_0000000140075F20(Handle_14007A460 tIn);
};

static __forceinline Handle_14007A460 TakeNextOf(int nId)
{
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    if (!pEntry)
        return Handle_14007A460();
    Handle_14007A460 tNext(static_cast<Handle_14007A460&&>(pEntry->tNext));
    return Handle_14007A460(static_cast<Handle_14007A460&&>(tNext));
}
static __forceinline Handle_14007A460 LeaveWith(int nId)
{
    g_00000001418E43E4 = 5;
    return TakeNextOf(nId);
}
// Leaves the game: drops what the session holds and goes back to the front end's callbacks.
// 0x0000000140075F20
Handle_14007A460 Step_140075F20::sub_0000000140075F20(Handle_14007A460 tIn)
{
    sub_0000000140072A90();
    reinterpret_cast<Owned_141D22448*>(&g_0000000141D22448)->Reset();
    sub_0000000140125CA0();
    sub_0000000140133F80();
    g_0000000141DEBB2C = false;
    g_0000000141DEBB2F = true;
    {
        Handler_14065E1B0* pEntry = g_00000001418FACC8;
        unsigned long long n = 8;
        while (n--)
        {
            Release(pEntry);
            ++pEntry;
        }
    }
    sub_00000001401356F0(0, 0);
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    if (pRegistry->pDF70)
    {
        Registry_140244490* pKeys = sub_0000000140244490();
        sub_000000014007FCD0((EntryArray_14007FCD0*)((char*)pKeys + 0x248), pRegistry->pDF70);
    }
    pRegistry->bReady = false;
    if (g_0000000141D26EF0)
        g_0000000141D26EF0->Clear();
    if (g_0000000141D26EF8)
        g_0000000141D26EF8->Clear();
    for (Table** ppTable = g_0000000141D26F10; ppTable != g_0000000141D26F10 + 4; ++ppTable)
    {
        if (*ppTable)
            (*ppTable)->Clear();
    }
    g_0000000141DCF2D8[g_0000000141DCF2D0++] = 3;
    Handler_140C3B400* pHandler = g_00000001418E5320;
    for (int i = 0; i < 7; ++i, ++pHandler)
        sub_000000014007AB40(pHandler->nId, pHandler->pfnCallback);
    sub_0000000140076790();
    sub_00000001400BD800();
    return LeaveWith(tIn.nId);
}
