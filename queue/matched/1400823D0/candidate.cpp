// iblis: std:c++17
struct Step_1400893F0;
void* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0

// A step that waits, by its id; it owns the callback under that id.
struct Handle_1400892B0
{
    int nId;                                // 0x00

    __forceinline Handle_1400892B0() : nId(0) {}
    __forceinline explicit Handle_1400892B0(int n) : nId(n) {}
    __forceinline Handle_1400892B0(Handle_1400892B0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
    __forceinline ~Handle_1400892B0() { Reset(); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_00000001400892B0(nOld);
    }
    __forceinline Handle_1400892B0& operator=(Handle_1400892B0&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_1400892B0 TakeNext();
    __forceinline Handle_1400892B0& Append(Handle_1400892B0&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_1400893F0
{
    char aCallback[0x28];                   // 0x00
    Handle_1400892B0 tNext;                 // 0x28
};
__forceinline Handle_1400892B0 Handle_1400892B0::TakeNext()
{
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    if (!pEntry)
        return Handle_1400892B0();
    Handle_1400892B0 tNext(static_cast<Handle_1400892B0&&>(pEntry->tNext));
    return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNext));
}
__forceinline Handle_1400892B0& Handle_1400892B0::Append(Handle_1400892B0&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_1400892B0&&>(tNew);
        return *this;
    }
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_1400893F0*)sub_00000001400893F0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}


struct Object_140085ED0;
struct Deleter_140085ED0
{
    void operator()(Object_140085ED0* pObject) const;   // 0x0000000140085ED0
};
struct Settings_077F30;
struct Owned_141E11688
{
    Settings_077F30* pObject;               // 0x00

    __forceinline void Reset()
    {
        Settings_077F30* pOld = pObject;
        pObject = nullptr;
        if (pOld)
            static_cast<Deleter_140085ED0*>(nullptr)->operator()(reinterpret_cast<Object_140085ED0*>(pOld));   // `this` is unused
    }
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

struct Handler_1406CDBD0
{
    char unk0x00[0x18];
};
extern Handler_1406CDBD0 g_00000001419E9D38[8];   // 0x00000001419E9D38
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern bool g_0000000141EDADCF;   // 0x0000000141EDADCF
void sub_000000014007E810();   // 0x000000014007E810
void sub_0000000140150DE0();   // 0x0000000140150DE0
void sub_0000000140160170();   // 0x0000000140160170
void sub_0000000140161930(int nUnused, int nValue);   // 0x0000000140161930
// iblis: differs this unit's own view of the types; same registers and sizes
void Release(Handler_1406CDBD0* pHandler);   // 0x0000000140663DD0
// iblis: differs this unit's own view of the types; same registers and sizes
struct EntryArray_14008F610;
void sub_000000014008F610(EntryArray_14008F610* pArray, void* pKey);   // 0x000000014008F610
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
struct Registry_1400D4F90
{
    char unk0x0000[0xD20];
    bool bReady;                            // 0x0D20
    char unk0x0D21[0xDF70 - 0xD21];
    void* pDF70;                            // 0xDF70
};
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90

struct Link_1405F83D0
{
    Link_1405F83D0* pNext;                  // 0x00
    Link_1405F83D0* pPrev;                  // 0x08
};

struct Target_1405F83D0
{
    int n00;                                // 0x00
    short n04;                              // 0x04
    char unk0x06[0x42 - 0x06];
    short n42;                              // 0x42
};

struct Node_1405F83D0
{
    char unk0x00[0x08];
    int nType;                              // 0x08
    char unk0x0C[0x1C - 0x0C];
    bool bActive;                           // 0x1C
    char unk0x1D[0x20 - 0x1D];
    void* p20;                              // 0x20
    Target_1405F83D0* pTarget;              // 0x28
    char unk0x30[0x38 - 0x30];
    void* p38;                              // 0x38
    char unk0x40[0x48 - 0x40];
    Link_1405F83D0 tLink;                   // 0x48
};

struct Owner_1405F83D0
{
    char unk0x00[0x48];
    Link_1405F83D0 tList;                   // 0x48
};

// The recorded body of the callee, here so that the compiler knows which registers it leaves alone.
// 0x00000001405F83D0
static __declspec(noinline) void sub_00000001405F83D0(Owner_1405F83D0* pOwner, Node_1405F83D0* pNode, bool bKeep)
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

    Link_1405F83D0* pLink = &pNode->tLink;
    if (pLink->pNext)
    {
        pLink->pPrev->pNext = pLink->pNext;
        pLink->pNext->pPrev = pLink->pPrev;
    }
    pLink->pPrev = nullptr;
    pLink->pNext = nullptr;

    Link_1405F83D0* pHead = &pOwner->tList;
    pLink->pPrev = pHead->pPrev;
    pLink->pNext = pHead;
    pHead->pPrev = pLink;
    pLink->pPrev->pNext = pLink;
}

struct Table
{
    char unk0x00[0x38];
    Link_1405F83D0 tActive;                 // 0x38

    __forceinline void Clear()
    {
        while (tActive.pNext != &tActive)
            sub_00000001405F83D0((Owner_1405F83D0*)this, (Node_1405F83D0*)((char*)tActive.pPrev - 0x48), true);
    }
};
extern Table* g_0000000141E16170;   // 0x0000000141E16170
extern Table* g_0000000141E16178;   // 0x0000000141E16178
extern Table* g_0000000141E16190[16];   // 0x0000000141E16190
extern int g_0000000141EBE5A8;   // 0x0000000141EBE5A8
extern int g_0000000141EBE5B0[];   // 0x0000000141EBE5B0
struct Handler_140CB6570
{
    int nId;                                // 0x00
    bool (*pfnCallback)();                  // 0x08
};
extern Handler_140CB6570 g_00000001419D4300[7];   // 0x00000001419D4300
void sub_0000000140089CE0(int nId, bool (*pfnCallback)());   // 0x0000000140089CE0
void sub_0000000140083290();   // 0x0000000140083290
extern int g_00000001419D33C4;   // 0x00000001419D33C4

struct Step_1400823D0
{
    Handle_1400892B0 sub_00000001400823D0(Handle_1400892B0 tIn);
};

static __forceinline Handle_1400892B0 TakeNextOf(int nId)
{
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    if (!pEntry)
        return Handle_1400892B0();
    Handle_1400892B0 tNext(static_cast<Handle_1400892B0&&>(pEntry->tNext));
    return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNext));
}
static __forceinline Handle_1400892B0 LeaveWith(int nId)
{
    g_00000001419D33C4 = 5;
    return TakeNextOf(nId);
}
// Leaves the game: drops what the session holds and goes back to the front end's callbacks.
// 0x00000001400823D0
Handle_1400892B0 Step_1400823D0::sub_00000001400823D0(Handle_1400892B0 tIn)
{
    sub_000000014007E810();
    reinterpret_cast<Owned_141E11688*>(&g_0000000141E11688)->Reset();
    sub_0000000140150DE0();
    sub_0000000140160170();
    g_0000000141EDADCC = false;
    g_0000000141EDADCF = true;
    {
        Handler_1406CDBD0* pEntry = g_00000001419E9D38;
        unsigned long long n = 8;
        while (n--)
        {
            Release(pEntry);
            ++pEntry;
        }
    }
    sub_0000000140161930(0, 0);
    Registry_1400D4F90* pRegistry = sub_00000001400D4F90();
    if (pRegistry->pDF70)
    {
        Registry_14028B4C0* pKeys = sub_000000014028B4C0();
        sub_000000014008F610((EntryArray_14008F610*)((char*)pKeys + 0x248), pRegistry->pDF70);
    }
    pRegistry->bReady = false;
    if (g_0000000141E16170)
        g_0000000141E16170->Clear();
    if (g_0000000141E16178)
        g_0000000141E16178->Clear();
    for (Table** ppTable = g_0000000141E16190; ppTable != g_0000000141E16190 + 4; ++ppTable)
    {
        if (*ppTable)
            (*ppTable)->Clear();
    }
    g_0000000141EBE5B0[g_0000000141EBE5A8++] = 3;
    Handler_140CB6570* pHandler = g_00000001419D4300;
    for (int i = 0; i < 7; ++i, ++pHandler)
        sub_0000000140089CE0(pHandler->nId, pHandler->pfnCallback);
    sub_0000000140083290();
    sub_00000001400D4F90();
    return LeaveWith(tIn.nId);
}
