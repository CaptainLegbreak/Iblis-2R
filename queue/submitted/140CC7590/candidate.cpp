struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct TempString_140CC7590 : String_140035890
{
    ~TempString_140CC7590()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

inline void Assign_140CC7590(String_140035890* pDst, TempString_140CC7590&& tSrc)
{
    ((String_140088E90*)pDst)->MoveFrom((String_140088E90&)tSrc);
}

struct Widget_140CC7590
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Refresh();                 // 0x10
    char pad08[0x50 - 0x08];
    bool bVisible;                          // 0x50
    char pad51[0x58 - 0x51];
    Widget_140CC7590** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x88 - 0x68];
    String_140035890 tText;                 // 0x88

    TempString_140CC7590 BuildText();       // 0x0000000140CC7660
    void Update();
};

struct Game_140CC7590
{
    char pad0[0x178];
    Widget_140CC7590* pFirst;               // 0x178
    char pad180[0x190 - 0x180];
    Widget_140CC7590* pSecond;              // 0x190
};

struct UI
{
    char pad0[0xd0];
    Game_140CC7590* group;                  // 0xd0
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// 0x0000000140CC7590
void Widget_140CC7590::Update()
{
    Game_140CC7590* pGame = g_0000000141EF6910->group;
    if (pGame->pFirst == this || pGame->pSecond == this)
    {
        Assign_140CC7590(&tText, BuildText());
    }
    if (bVisible)
    {
        for (Widget_140CC7590** pp = ppChildren, **ppEnd = ppChildren + nChildren; pp != ppEnd; ++pp)
        {
            Widget_140CC7590* pChild = *pp;
            if (pChild->bVisible)
                pChild->Refresh();
        }
    }
}
