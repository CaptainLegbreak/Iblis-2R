extern const char g_00000001417EB778[];   // 0x00000001417EB778
extern void* g_0000000141DEAF58;   // 0x0000000141DEAF58

void sub_0000000140713320();   // 0x0000000140713320

struct Base_141275290
{
    const void* pVtbl;

    Base_141275290() { pVtbl = g_00000001417EB778; }
};

struct Object_141275290 : Base_141275290
{
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
    void* pUnk20;                           // 0x20
    void* pUnk28;                           // 0x28
    void* pUnk30;                           // 0x30
    int nUnk38;                             // 0x38
    bool bUnk3C;                            // 0x3C
    void* pUnk40;                           // 0x40
    void* pUnk48;                           // 0x48
    void* pString50;                        // 0x50
    int nUnk58;                             // 0x58

    Object_141275290();
};

// 0x0000000141275290
Object_141275290::Object_141275290()
    : pUnk08(nullptr)
{
    sub_0000000140713320();
    pString50 = g_0000000141DEAF58;
    pUnk10 = nullptr;
    pUnk18 = nullptr;
    pUnk20 = nullptr;
    nUnk38 = 0;
    pUnk28 = nullptr;
    pUnk30 = nullptr;
    pUnk40 = nullptr;
    bUnk3C = false;
    pUnk48 = nullptr;
    nUnk58 = 0;
}
