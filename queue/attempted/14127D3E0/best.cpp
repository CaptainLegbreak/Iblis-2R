extern void* g_00000001417EC858[];   // 0x00000001417EC858
extern void* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140713320();   // 0x0000000140713320

struct Base_14127D3E0
{
    void** pVtable;
    void* pMetadata;    // +0x08
    Base_14127D3E0() : pMetadata(nullptr) {}
};

struct Message_14127D3E0 : Base_14127D3E0
{
    void* pCached;      // +0x10
    void* pText0;       // +0x18
    void* pText1;       // +0x20
    void* pText2;       // +0x28
    void* pText3;       // +0x30
    void* pText4;       // +0x38
    void* pText5;       // +0x40
    int nSize;          // +0x48

    Message_14127D3E0();
};

// 0x000000014127D3E0
Message_14127D3E0::Message_14127D3E0()
{
    pVtable = g_00000001417EC858;
    sub_0000000140713320();
    void* pEmpty = g_0000000141DEAF58;
    pCached = nullptr;
    pText0 = pEmpty;
    pText1 = pEmpty;
    pText2 = pEmpty;
    pText3 = pEmpty;
    pText4 = pEmpty;
    pText5 = pEmpty;
    nSize = 0;
}
