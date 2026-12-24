extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DE56A5;   // 0x0000000141DE56A5
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern bool g_0000000141DEBE23;   // 0x0000000141DEBE23
extern bool g_0000000141DEBE8C;   // 0x0000000141DEBE8C
extern bool g_0000000141DEF18F;   // 0x0000000141DEF18F
extern void** g_0000000141DFF360;   // 0x0000000141DFF360
extern int g_0000000141E9ACD0;   // 0x0000000141E9ACD0
// iblis: differs this function reads the dword just past the static slot table, not a slot

struct UI
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Refresh();                     // 0x20
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The slot table constructor; the build calls it with no arguments, since the table is at a fixed address.
void sub_0000000140135760();   // 0x0000000140135760
struct Slot_14012CDF0 { ~Slot_14012CDF0(); unsigned char pad[0x1c8]; };   // 0x0000000140135B60
struct Tail_14012CDF0 { ~Tail_14012CDF0(); unsigned char pad[8]; };   // 0x0000000140077120
struct Static_14012CDF0
{
    Static_14012CDF0() { sub_0000000140135760(); }
    Slot_14012CDF0 aSlots[8];
    int nCount;
    int aPad[3];
    Tail_14012CDF0 tTail;
};

struct Setting_0000000140093760;
struct sub_00000001407B2D20_Pipe;
Setting_0000000140093760* sub_0000000140141D70();   // 0x0000000140141D70
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs returns the status this caller tests
void sub_00000001404B75E0(void** p);   // 0x00000001404B75E0
void sub_0000000140C2BA90();   // 0x0000000140C2BA90

struct Instance_14152C930
{
    char pad0000[0x6746];
    unsigned short nSelected;                   // 0x6746
    bool bDirty;                                // 0x6748
    char pad6749[0x126808 - 0x6749];
    bool bRefresh;                              // 0x126808
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Screen_140655300
{
    char pad00[0x90];
    bool b90;                                   // 0x90
    char pad91[0xA0 - 0x91];
    bool bA0;                                   // 0xA0
    char padA1[0xD8 - 0xA1];
    void* pD8;                                  // 0xD8
    void* pE0;                                  // 0xE0

    void Leave();
};
void sub_00000001406555E0(Screen_140655300* pThis, int nValue);   // 0x00000001406555E0

// 0x0000000140655300
void Screen_140655300::Leave()
{
    b90 = false;
    bA0 = false;
    sub_00000001406555E0(this, 0);
    g_0000000141DEBE23 = false;
    g_0000000141DEBE8C = false;
    if (sub_00000001407B2D20((sub_00000001407B2D20_Pipe*)sub_0000000140141D70()))
        g_0000000141DE56A5 = true;
    static Static_14012CDF0 s_tInit;
    --g_0000000141E9ACD0;
    if (!g_0000000141DCF25F)
        g_0000000141DEBB2C = true;
    sub_0000000140C2BA90();
    sub_00000001404B75E0(g_0000000141DFF360);
    g_0000000141DFF360 = nullptr;
    g_0000000141DEF18F = false;
    Instance_14152C930* pInstance = sub_00000001407EA880();
    pInstance->nSelected = 0xFFFF;
    pInstance->bRefresh = true;
    pInstance->bDirty = true;
    if (pD8 && pE0 && g_0000000141E076A8)
        g_0000000141E076A8->Refresh();
}
