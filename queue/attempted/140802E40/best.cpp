struct Owner;
Owner* sub_00000001408643F0(Owner* self);   // 0x00000001408643F0
struct Array_1408644A0;
Array_1408644A0* sub_00000001408644A0(Array_1408644A0* a);   // 0x00000001408644A0
struct Array_0000000140865790;
void sub_0000000140865790(Array_0000000140865790* pArray);   // 0x0000000140865790
struct Object_1408662E0
{
    char aData[0x68];
};
void sub_00000001408662E0(Object_1408662E0* pValue);   // 0x00000001408662E0
void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70

struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};

struct Entry_140865FE0
{
    unsigned long long nKey;             // 0x00
    Object_1408662E0 tValue;             // 0x08

    __forceinline ~Entry_140865FE0() { sub_00000001408662E0(&tValue); }
};
struct Table_140865FE0
{
    Entry_140865FE0* pEntries;           // 0x00
    unsigned long long nCount;           // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bNotOwned : 1;
};
extern Table_140865FE0 g_0000000141D5F7B0;   // 0x0000000141D5F7B0

// A stream that is bound to a target and owned through a global.
struct Stream_140802E40
{
    char unk0x00[0x18];
    void* p18;                              // 0x18
    char unk0x20[0x10];
    void* p30;                              // 0x30
    char unk0x38[0x10];
    Target_14090D9E0* pTarget;              // 0x48 (the target object itself starts here)
};

extern Stream_140802E40* g_0000000141CFB8B8;   // 0x0000000141CFB8B8
extern Stream_140802E40* g_0000000141CFB8A8;   // 0x0000000141CFB8A8
extern Stream_140802E40* g_0000000141CFB8B0;   // 0x0000000141CFB8B0
extern Array_0000000140865790* g_0000000141CFB8A0;   // 0x0000000141CFB8A0
extern Array_0000000140865790* g_0000000141CFB098;   // 0x0000000141CFB098
extern void* g_0000000141D5F7D0;   // 0x0000000141D5F7D0

struct Game_140802E40
{
    char unk0x00000[0x25F88];
    char* pClient;                          // 0x25F88

    void sub_0000000140802E40();
};

static __forceinline void Release(Stream_140802E40* const& pStream, Game_140802E40* pGame)
{
    Stream_140802E40* p = pStream;
    if (!p)
        return;
    Owner_14090DE10* pOwner = (Owner_14090DE10*)(pGame->pClient + 0x348);
    p->p30 = nullptr;
    p->p18 = nullptr;
    if (p->pTarget)
        ((Target_14090D9E0*)&p->pTarget)->sub_000000014090D9E0(pOwner);
    if (pStream)
        sub_00000001408643F0((Owner*)pStream);
}

static __forceinline void Release(Array_0000000140865790* const& pArray)
{
    if (!pArray)
        return;
    sub_0000000140865790(pArray);
    if (pArray)
        sub_00000001408644A0((Array_1408644A0*)pArray);
}

// Frees the game's streams and arrays and empties the global table.
// 0x0000000140802E40
void Game_140802E40::sub_0000000140802E40()
{
    Release(g_0000000141CFB8B8, this);
    Release(g_0000000141CFB8A8, this);
    Release(g_0000000141CFB8B0, this);
    Release(g_0000000141CFB8A0);
    Release(g_0000000141CFB098);
    Table_140865FE0* pTable = &g_0000000141D5F7B0;
    Entry_140865FE0* pEnd = pTable->pEntries + pTable->nCount;
    for (Entry_140865FE0* p = pTable->pEntries; p != pEnd; ++p)
        p->~Entry_140865FE0();
    pTable->nCount = 0;
    if (g_0000000141D5F7D0)
        sub_00000001407DBB70(g_0000000141D5F7D0);
    g_0000000141D5F7D0 = nullptr;
}
