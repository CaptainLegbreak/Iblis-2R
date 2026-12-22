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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct String_140035890
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    String_140035890() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { *pData = 0; }
};
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount_p);   // 0x0000000140069E00

struct Object_140CF2B40;
void sub_0000000140CF2B40(void* pUnused, Object_140CF2B40* pObject);   // 0x0000000140CF2B40
struct Widget;
Widget* sub_0000000140CF2840();   // 0x0000000140CF2840
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_0000000141799400[];   // 0x0000000141799400

struct Settings_140CF1D90
{
    char unk000[0x118];
    int nValue;                             // 0x118
    bool bHasValue;                         // 0x11C
};
struct Widget_140CF1D90
{
    char unk000[0x178];
    Settings_140CF1D90* pSettings;          // 0x178
};
struct Screen_140CF1D90
{
    char unk000[0x188];
    Widget_140CF1D90* pFocus;               // 0x188
};
struct UI_140CF1D90
{
    char unk000[0xD0];
    Screen_140CF1D90* pScreen;              // 0xD0
};
struct Text_140CF1D90
{
    char unk000[0x558];
    const char* pText;                      // 0x558
    unsigned long long nLength;             // 0x560
};

struct Owner_140CF1D90;

struct ItemBase_140CF1D90
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    Object_140CF2B40* pOwned;               // 0x10
    int nValue;                             // 0x18

    ItemBase_140CF1D90(void* pContext) : p08(pContext), pOwned(nullptr), nValue(-1) { pVtbl = g_0000000141799400; }
};

struct Item_140CF1D90 : ItemBase_140CF1D90
{
    String_140035890 tText;                 // 0x20

    Item_140CF1D90(Owner_140CF1D90* pOwner);
};

struct Owner_140CF1D90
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
    Object_140CF2B40* pPending;             // 0x168
    char unk170[0x3E8 - 0x170];
    Text_140CF1D90* pText;                  // 0x3E8

    struct Result
    {
        Item_140CF1D90* pItem;
        struct Block_140CF1D90* pBlock;
        bool bEngaged;
        Result() : bEngaged(false) {}
        Result(Item_140CF1D90* p, Block_140CF1D90* b) { pBlock = b; pItem = p; bEngaged = true; }
    };
    Result sub_0000000140CF1D90();
};

inline Item_140CF1D90::Item_140CF1D90(Owner_140CF1D90* pOwner)
    : ItemBase_140CF1D90(pOwner->Slot11()), tText()
{
    if (pOwner->pPending)
    {
        Object_140CF2B40* pNew = pOwner->pPending;
        pOwner->pPending = nullptr;
        Object_140CF2B40* pOld = pOwned;
        pOwned = pNew;
        if (pOld)
            sub_0000000140CF2B40(nullptr, pOld);
        Widget_140CF1D90* pWidget = (Widget_140CF1D90*)sub_0000000140CF2840();
        if (pWidget && pWidget->pSettings && ((UI_140CF1D90*)g_0000000141EF6910)->pScreen->pFocus == pWidget)
            nValue = pWidget->pSettings->bHasValue ? pWidget->pSettings->nValue : -1;
        if (pOwner->pText)
            sub_0000000140069E00(&tText, pOwner->pText->pText, Param2_140069E00{ pOwner->pText->nLength });
    }
}

struct BlockBase_140CF1D90
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    BlockBase_140CF1D90() : nUses(1), nWeaks(1) { pVtbl = g_00000001417320F0; }
};

struct Block_140CF1D90 : BlockBase_140CF1D90
{
    Item_140CF1D90 tItem;                   // 0x10

    Block_140CF1D90(Owner_140CF1D90* pOwner) : tItem(pOwner) {}
};

inline void* operator new(unsigned long long nSize, IAllocator* pAllocator) noexcept
{
    return pAllocator->Alloc(nSize, 0x10);
}
inline void operator delete(void*, IAllocator*) noexcept
{
}

// 0x0000000140CF1D90
Owner_140CF1D90::Result Owner_140CF1D90::sub_0000000140CF1D90()
{
    if (bEnabled)
    {
        Block_140CF1D90* pBlock = new (GetAllocator()) Block_140CF1D90(this);
        return Result(&pBlock->tItem, pBlock);
    }
    return Result();
}
