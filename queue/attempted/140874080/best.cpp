struct Owner;
Owner* sub_00000001408D58F0(Owner* self);   // 0x00000001408D58F0
struct Array_1408D59A0;
Array_1408D59A0* sub_00000001408D59A0(Array_1408D59A0* a);   // 0x00000001408D59A0
struct Array_00000001408D6C90;
void sub_00000001408D6C90(Array_00000001408D6C90* pArray);   // 0x00000001408D6C90
struct Object_1408D77E0
{
    char aData[0x68];
};
void sub_00000001408D77E0(Object_1408D77E0* pValue);   // 0x00000001408D77E0
void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0

struct Owner_1409809B0;
struct Target_140980580
{
    void sub_0000000140980580(Owner_1409809B0* pOwner);   // 0x0000000140980580
};

struct Entry_1408D74E0
{
    unsigned long long nKey;             // 0x00
    Object_1408D77E0 tValue;             // 0x08

    __forceinline ~Entry_1408D74E0() { sub_00000001408D77E0(&tValue); }
};
struct Table_1408D74E0
{
    Entry_1408D74E0* pEntries;           // 0x00
    unsigned long long nCount;           // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bNotOwned : 1;
};
extern Table_1408D74E0 g_0000000141E4EA60;   // 0x0000000141E4EA60

// A stream that is bound to a target and owned through a global.
struct Stream_140874080
{
    char unk0x00[0x18];
    void* p18;                              // 0x18
    char unk0x20[0x10];
    void* p30;                              // 0x30
    char unk0x38[0x10];
    Target_140980580* pTarget;              // 0x48 (the target object itself starts here)
};

extern Stream_140874080* g_0000000141DEAAB8;   // 0x0000000141DEAAB8
extern Stream_140874080* g_0000000141DEAAA0;   // 0x0000000141DEAAA0
extern Stream_140874080* g_0000000141DEAAC0;   // 0x0000000141DEAAC0
extern Array_00000001408D6C90* g_0000000141DEAAA8;   // 0x0000000141DEAAA8
extern Array_00000001408D6C90* g_0000000141DEAAB0;   // 0x0000000141DEAAB0
extern void* g_0000000141E4EA80;   // 0x0000000141E4EA80

struct Game_140874080
{
    char unk0x00000[0x25F88];
    char* pClient;                          // 0x25F88

    void sub_0000000140874080();
};

static __forceinline void Release(Stream_140874080* const& pStream, Game_140874080* pGame)
{
    Stream_140874080* p = pStream;
    if (!p)
        return;
    Owner_1409809B0* pOwner = (Owner_1409809B0*)(pGame->pClient + 0x348);
    p->p30 = nullptr;
    p->p18 = nullptr;
    if (p->pTarget)
        ((Target_140980580*)&p->pTarget)->sub_0000000140980580(pOwner);
    if (pStream)
        sub_00000001408D58F0((Owner*)pStream);
}

static __forceinline void Release(Array_00000001408D6C90* const& pArray)
{
    if (!pArray)
        return;
    sub_00000001408D6C90(pArray);
    if (pArray)
        sub_00000001408D59A0((Array_1408D59A0*)pArray);
}

// Frees the game's streams and arrays and empties the global table.
// 0x0000000140874080
void Game_140874080::sub_0000000140874080()
{
    Release(g_0000000141DEAAB8, this);
    Release(g_0000000141DEAAA0, this);
    Release(g_0000000141DEAAC0, this);
    Release(g_0000000141DEAAA8);
    Release(g_0000000141DEAAB0);
    Table_1408D74E0* pTable = &g_0000000141E4EA60;
    Entry_1408D74E0* pEnd = pTable->pEntries + pTable->nCount;
    for (Entry_1408D74E0* p = pTable->pEntries; p != pEnd; ++p)
        p->~Entry_1408D74E0();
    pTable->nCount = 0;
    if (g_0000000141E4EA80)
        sub_000000014084CCB0(g_0000000141E4EA80);
    g_0000000141E4EA80 = nullptr;
}
