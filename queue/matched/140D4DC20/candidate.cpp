struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

struct sub_0000000140D2F620_Object;

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8
void sub_0000000140CFDC00(void* pQueue, sub_0000000140D2F620_Object* pObject);   // 0x0000000140CFDC00

struct sub_0000000140D4DC20_Base
{
    void* pVtbl;
};

struct sub_0000000140D4DC20_Base0
{
    char aUnk00[0x30];
    Holder_0000000140CDA760* pManager;   // 0x30
};

struct sub_0000000140D4DC20_Owner : sub_0000000140D4DC20_Base0, sub_0000000140D4DC20_Base
{
    char aUnk40[0x338 - 0x40];
    sub_0000000140D2F620_Object* pPending;   // 0x338
};

// 0x0000000140D4DC20
int sub_0000000140D4DC20(sub_0000000140D4DC20_Base* pBase)
{
    sub_0000000140D4DC20_Owner* pOwner = static_cast<sub_0000000140D4DC20_Owner*>(pBase);
    Holder_0000000140CDA760* pManager = pOwner->pManager;
    g_00000001418A95B8 = pManager;
    if (pOwner->pPending)
        sub_0000000140CFDC00(pManager->pSettings, pOwner->pPending);
    pOwner->pPending = nullptr;
    return 0;
}
