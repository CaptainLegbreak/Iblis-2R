extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0

extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

struct Initializer_140C46950
{
    Initializer_140C46950()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Child_140C46950
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();              // slot 6 (+0x30)

    unsigned char aUnknown08[0x50 - 0x08];
    bool bActive;                       // 0x50
};

struct Children_140C46950
{
    Child_140C46950** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_140C46950** begin() const { return ppData; }
    Child_140C46950** end() const { return ppData + nSize; }
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
struct sub_0000000140CC1B10_Object;
void sub_0000000140C45690(sub_0000000140CC1B10_Object* pObject);   // 0x0000000140C45690

struct Panel_140C46950
{
    char aUnknown00[0x58];
    Children_140C46950 tChildren;           // 0x58
};

// Counts one more open panel, then updates every active child.
// 0x0000000140C46950
void sub_0000000140C46950(Panel_140C46950* pPanel)
{
    sub_0000000140C45690(reinterpret_cast<sub_0000000140CC1B10_Object*>(pPanel));
    static Initializer_140C46950 s_tInit;
    ++*(int*)g_0000000141E9ACD0;
    if (g_0000000141DCF25F)
        sub_00000001405FECC0(reinterpret_cast<Object_140C4D2B0*>(pPanel));
    for (Child_140C46950* pChild : pPanel->tChildren)
    {
        if (pChild->bActive)
            pChild->Update();
    }
}
