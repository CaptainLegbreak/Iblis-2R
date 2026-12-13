struct Settings_0000000140D5E9C0;
struct sub_0000000140DB38F0_Object;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

void sub_0000000140D81ED0(void* pSettings, sub_0000000140DB38F0_Object* pObject);   // 0x0000000140D81ED0

struct sub_0000000140DD4FE0_Listener
{
    void* pVtbl;
};

struct sub_0000000140DD4FE0_Screen
{
    char pad0x00[0x30];
    Holder_0000000140D5E9C0* pHolder;                   // 0x30
    sub_0000000140DD4FE0_Listener tListener;            // 0x38
    char pad0x40[0x188];
    sub_0000000140DB38F0_Object* pObject;               // 0x1C8
};

// 0x0000000140DD4FE0
int sub_0000000140DD4FE0(sub_0000000140DD4FE0_Listener* pListener)
{
    sub_0000000140DD4FE0_Screen* pScreen = pListener
        ? reinterpret_cast<sub_0000000140DD4FE0_Screen*>(reinterpret_cast<char*>(pListener) - 0x38)
        : nullptr;
    Holder_0000000140D5E9C0* pHolder = pScreen->pHolder;
    g_0000000141998658 = pHolder;
    if (pScreen->pObject)
    {
        sub_0000000140D81ED0(pHolder->pSettings, pScreen->pObject);
        pScreen->pObject = nullptr;
    }
    return 0;
}
