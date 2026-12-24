struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct String_1400357E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    String_1400357E0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { *pData = 0; }
};
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount_p);   // 0x00000001400648B0

struct Object_140C721E0;
void sub_0000000140C721E0(void* pUnused, Object_140C721E0* pObject);   // 0x0000000140C721E0
struct Widget;
Widget* sub_0000000140C71E40();   // 0x0000000140C71E40
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_00000001416ABCF0[];   // 0x00000001416ABCF0

struct Settings_140C711E0
{
    char unk000[0x118];
    int nValue;                             // 0x118
    bool bHasValue;                         // 0x11C
};
struct Widget_140C711E0
{
    char unk000[0x178];
    Settings_140C711E0* pSettings;          // 0x178
};
struct Screen_140C711E0
{
    char unk000[0x188];
    Widget_140C711E0* pFocus;               // 0x188
};
struct UI_140C711E0
{
    char unk000[0xD0];
    Screen_140C711E0* pScreen;              // 0xD0
};
struct Text_140C711E0
{
    char unk000[0x558];
    const char* pText;                      // 0x558
    unsigned long long nLength;             // 0x560
};

struct Owner_140C711E0;

struct ItemBase_140C711E0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Object_140C721E0* pOwned;               // 0x10
    int nValue;                             // 0x18

    ItemBase_140C711E0(void* pContext) : p08(pContext), pOwned(nullptr), nValue(-1) { pVtbl = g_00000001416ABCF0; }
};

struct Item_140C711E0 : ItemBase_140C711E0
{
    String_1400357E0 tText;                 // 0x20

    Item_140C711E0(Owner_140C711E0* pOwner);
};

struct Owner_140C711E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void* Slot11();
    char unk008[0x48];
    bool bEnabled;                          // 0x50
    char unk051[0x168 - 0x51];
    Object_140C721E0* pPending;             // 0x168
    char unk170[0x3E8 - 0x170];
    Text_140C711E0* pText;                  // 0x3E8

    struct Result
    {
        Item_140C711E0* pItem;
        struct Block_140C711E0* pBlock;
        bool bEngaged;
        Result() : bEngaged(false) {}
        Result(Item_140C711E0* p, Block_140C711E0* b) { pBlock = b; pItem = p; bEngaged = true; }
    };
    Result sub_0000000140C711E0();
};

inline Item_140C711E0::Item_140C711E0(Owner_140C711E0* pOwner)
    : ItemBase_140C711E0(pOwner->Slot11()), tText()
{
    if (pOwner->pPending)
    {
        Object_140C721E0* pNew = pOwner->pPending;
        pOwner->pPending = nullptr;
        Object_140C721E0* pOld = pOwned;
        pOwned = pNew;
        if (pOld)
            sub_0000000140C721E0(nullptr, pOld);
        Widget_140C711E0* pWidget = (Widget_140C711E0*)sub_0000000140C71E40();
        if (pWidget && pWidget->pSettings && ((UI_140C711E0*)g_0000000141E076A8)->pScreen->pFocus == pWidget)
            nValue = pWidget->pSettings->bHasValue ? pWidget->pSettings->nValue : -1;
        if (pOwner->pText)
            sub_00000001400648B0(&tText, pOwner->pText->pText, Param2_1400648B0{ pOwner->pText->nLength });
    }
}

struct BlockBase_140C711E0
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    BlockBase_140C711E0() : nUses(1), nWeaks(1) { pVtbl = g_0000000141645AF8; }
};

struct Block_140C711E0 : BlockBase_140C711E0
{
    Item_140C711E0 tItem;                   // 0x10

    Block_140C711E0(Owner_140C711E0* pOwner) : tItem(pOwner) {}
};

inline void* operator new(unsigned long long nSize, IAllocator* pAllocator) noexcept
{
    return pAllocator->Alloc(nSize, 0x10);
}
inline void operator delete(void*, IAllocator*) noexcept
{
}

// 0x0000000140C711E0
Owner_140C711E0::Result Owner_140C711E0::sub_0000000140C711E0()
{
    if (bEnabled)
    {
        Block_140C711E0* pBlock = new (GetAllocator()) Block_140C711E0(this);
        return Result(&pBlock->tItem, pBlock);
    }
    return Result();
}
