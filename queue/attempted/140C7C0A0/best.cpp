extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

struct Array_1400C3D00;
void sub_00000001400C3D00(Array_1400C3D00* pArray);   // 0x00000001400C3D00
void sub_00000001405FEA90(char* pThis);   // 0x00000001405FEA90
// iblis: differs the base destructor (Widget_1405FEA90::~Widget_1405FEA90), called here as a function on this object

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_00000001416A8970[];   // 0x00000001416A8970

struct Initializer_0000000140C7C0A0
{
    Initializer_0000000140C7C0A0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Widget_140C7C0A0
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
// 0x0000000140C7C0A0
void sub_0000000140C7C0A0(Widget_140C7C0A0* pThis)
{
    pThis->pVtable = g_00000001416A8970;
    if (pThis->bVisible && pThis->bCounted)
    {
        static Initializer_0000000140C7C0A0 s_tInit;
        --*(int*)g_0000000141E9ACD0;
    }
    if (pThis->nTextCapacity >= 0)
    {
        char* pText = pThis->pText;
        sub_0000000140B3AC60()->Free(pText);
    }
    sub_00000001400C3D00(reinterpret_cast<Array_1400C3D00*>(pThis->tMember));
    sub_00000001405FEA90(reinterpret_cast<char*>(pThis));
}
