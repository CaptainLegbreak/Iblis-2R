struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

struct sub_0000000140DB38F0_Object;

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
void sub_0000000140D81ED0(void* pQueue, sub_0000000140DB38F0_Object* pObject);   // 0x0000000140D81ED0

struct sub_0000000140DD1EF0_Base
{
    void* pVtbl;
};

struct sub_0000000140DD1EF0_Base0
{
    char aUnk00[0x30];
    Holder_0000000140D5E9C0* pManager;   // 0x30
};

struct sub_0000000140DD1EF0_Owner : sub_0000000140DD1EF0_Base0, sub_0000000140DD1EF0_Base
{
    char aUnk40[0x338 - 0x40];
    sub_0000000140DB38F0_Object* pPending;   // 0x338
};

// 0x0000000140DD1EF0
int sub_0000000140DD1EF0(sub_0000000140DD1EF0_Base* pBase)
{
    sub_0000000140DD1EF0_Owner* pOwner = static_cast<sub_0000000140DD1EF0_Owner*>(pBase);
    Holder_0000000140D5E9C0* pManager = pOwner->pManager;
    g_0000000141998658 = pManager;
    if (pOwner->pPending)
        sub_0000000140D81ED0(pManager->pSettings, pOwner->pPending);
    pOwner->pPending = nullptr;
    return 0;
}
