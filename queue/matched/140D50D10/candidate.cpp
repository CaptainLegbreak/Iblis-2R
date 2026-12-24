struct Settings_0000000140CDA760;
struct sub_0000000140D2F620_Object;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

void sub_0000000140CFDC00(void* pSettings, sub_0000000140D2F620_Object* pObject);   // 0x0000000140CFDC00

struct sub_0000000140D50D10_Listener
{
    void* pVtbl;
};

struct sub_0000000140D50D10_Screen
{
    char pad0x00[0x30];
    Holder_0000000140CDA760* pHolder;                   // 0x30
    sub_0000000140D50D10_Listener tListener;            // 0x38
    char pad0x40[0x188];
    sub_0000000140D2F620_Object* pObject;               // 0x1C8
};

// 0x0000000140D50D10
int sub_0000000140D50D10(sub_0000000140D50D10_Listener* pListener)
{
    sub_0000000140D50D10_Screen* pScreen = pListener
        ? reinterpret_cast<sub_0000000140D50D10_Screen*>(reinterpret_cast<char*>(pListener) - 0x38)
        : nullptr;
    Holder_0000000140CDA760* pHolder = pScreen->pHolder;
    g_00000001418A95B8 = pHolder;
    if (pScreen->pObject)
    {
        sub_0000000140CFDC00(pHolder->pSettings, pScreen->pObject);
        pScreen->pObject = nullptr;
    }
    return 0;
}
