extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141ED497D;   // 0x0000000141ED497D
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern bool g_0000000141EDB08B;   // 0x0000000141EDB08B
extern bool g_0000000141EDB0F4;   // 0x0000000141EDB0F4
extern bool g_0000000141EDE58A;   // 0x0000000141EDE58A
extern void** g_0000000141EDE5C8;   // 0x0000000141EDE5C8
extern int g_0000000141F8A0E0;   // 0x0000000141F8A0E0
// iblis: differs this function reads the dword just past the static slot table, not a slot

struct UI
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Refresh();                     // 0x20
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The slot table constructor; the build calls it with no arguments, since the table is at a fixed address.
void sub_00000001401619A0();   // 0x00000001401619A0
struct Slot_140157DD0 { ~Slot_140157DD0(); unsigned char pad[0x1c8]; };   // 0x0000000140161DA0
struct Tail_140157DD0 { ~Tail_140157DD0(); unsigned char pad[8]; };   // 0x0000000140085E30
struct Static_140157DD0
{
    Static_140157DD0() { sub_00000001401619A0(); }
    Slot_140157DD0 aSlots[8];
    int nCount;
    int aPad[3];
    Tail_140157DD0 tTail;
};

struct Setting_00000001400A4060;
struct sub_0000000140823E40_Pipe;
Setting_00000001400A4060* sub_0000000140170510();   // 0x0000000140170510
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs returns the status this caller tests
void sub_0000000140525EB0(void** p);   // 0x0000000140525EB0
void sub_0000000140CA75A0();   // 0x0000000140CA75A0

struct Instance_1415BB0D0
{
    char pad0000[0x6746];
    unsigned short nSelected;                   // 0x6746
    bool bDirty;                                // 0x6748
    char pad6749[0x126808 - 0x6749];
    bool bRefresh;                              // 0x126808
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct Screen_1406C4BE0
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
void sub_00000001406C4EC0(Screen_1406C4BE0* pThis, int nValue);   // 0x00000001406C4EC0

// 0x00000001406C4BE0
void Screen_1406C4BE0::Leave()
{
    b90 = false;
    bA0 = false;
    sub_00000001406C4EC0(this, 0);
    g_0000000141EDB08B = false;
    g_0000000141EDB0F4 = false;
    if (sub_0000000140823E40((sub_0000000140823E40_Pipe*)sub_0000000140170510()))
        g_0000000141ED497D = true;
    static Static_140157DD0 s_tInit;
    --g_0000000141F8A0E0;
    if (!g_0000000141EBE4B7)
        g_0000000141EDADCC = true;
    sub_0000000140CA75A0();
    sub_0000000140525EB0(g_0000000141EDE5C8);
    g_0000000141EDE5C8 = nullptr;
    g_0000000141EDE58A = false;
    Instance_1415BB0D0* pInstance = sub_000000014085BA30();
    pInstance->nSelected = 0xFFFF;
    pInstance->bRefresh = true;
    pInstance->bDirty = true;
    if (pD8 && pE0 && g_0000000141EF6910)
        g_0000000141EF6910->Refresh();
}
