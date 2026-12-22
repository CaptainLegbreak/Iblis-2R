extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0

struct Array_140CA9F90;
void sub_0000000140CA9F90(Array_140CA9F90* pArray);   // 0x0000000140CA9F90
void sub_000000014066E3D0(char* pThis);   // 0x000000014066E3D0
// iblis: differs the base destructor (Widget_14066E3D0::~Widget_14066E3D0), called here as a function on this object

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_0000000141795CE8[];   // 0x0000000141795CE8

struct Initializer_0000000140CFEEA0
{
    Initializer_0000000140CFEEA0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Widget_140CFEEA0
{
    const void* pVtable;                    // 0x000
    char unk0x008[0x51 - 0x08];
    bool bVisible;                          // 0x051
    char unk0x052[0x188 - 0x52];
    char tMember[0x20];                     // 0x188
    char* pText;                            // 0x1A8
    unsigned long long nTextLength;         // 0x1B0
    long long nTextCapacity;                // 0x1B8  negative: the text is in the local buffer
    char unk0x1C0[0x1E0 - 0x1C0];
    bool bCounted;                          // 0x1E0
};

// Destructor: a visible widget that was counted drops out of the shared count; then its text, the member at +0x188
// and the base are destroyed.
// 0x0000000140CFEEA0
void sub_0000000140CFEEA0(Widget_140CFEEA0* pThis)
{
    pThis->pVtable = g_0000000141795CE8;
    if (pThis->bVisible && pThis->bCounted)
    {
        static Initializer_0000000140CFEEA0 s_tInit;
        --*(int*)g_0000000141F8A0E0;
    }
    if (pThis->nTextCapacity >= 0)
    {
        char* pText = pThis->pText;
        sub_0000000140BB4BD0()->Free(pText);
    }
    sub_0000000140CA9F90(reinterpret_cast<Array_140CA9F90*>(pThis->tMember));
    sub_000000014066E3D0(reinterpret_cast<char*>(pThis));
}
