#include <new>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};
void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141632588[];   // 0x0000000141632588

struct Initializer_140160410
{
    Initializer_140160410()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Peer_140160410
{
    char unk0x000[0xDC4];
    int nValue;                             // 0xDC4
};
// An optional value: raw storage for the value, then the engaged flag. The value is constructed in place, so assigning a
// plain value goes through a temporary whose slot stays reserved in the frame.
struct OptionalInt_140160410
{
    alignas(int) char aValue[sizeof(int)];     // 0x00
    bool bHasValue;                            // 0x04

    int& Get() { return *reinterpret_cast<int*>(aValue); }
    const int& Get() const { return *reinterpret_cast<const int*>(aValue); }

    OptionalInt_140160410(int nValue)
    {
        new (&Get()) int(nValue);
        bHasValue = true;
    }

    OptionalInt_140160410& operator=(const OptionalInt_140160410& tOther)
    {
        if (tOther.bHasValue)
        {
            if (bHasValue)
                Get() = tOther.Get();
            else
            {
                new (&Get()) int(tOther.Get());
                bHasValue = true;
            }
        }
        else
            bHasValue = false;
        return *this;
    }
};
extern OptionalInt_140160410 g_0000000141D25738;   // 0x0000000141D25738

struct Object_140160410
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x51 - 0x08];
    bool bCounted;                          // 0x051
    char unk0x052[0x170 - 0x52];
    Peer_140160410* pPeer;                  // 0x170
    char unk0x178[0x188 - 0x178];
    char unk0x188[0x1E0 - 0x188];
};

// Deleting destructor: sets the class vtable, drops one from the count of open blocking panels when this one was counted,
// keeping its peer's value, destroys the base, then frees the object if asked.
// 0x0000000140160410
Object_140160410* sub_0000000140160410(Object_140160410* pThis, unsigned int nFlags)
{
    pThis->pVtbl = (void**)g_0000000141632588;
    if (pThis->bCounted)
    {
        static Initializer_140160410 s_tInit;
        --*(int*)g_0000000141E9ACD0;
        if (pThis->pPeer)
        {
            g_0000000141D25738 = pThis->pPeer->nValue;
        }
    }
    ((Widget_1405FEA90*)pThis)->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, sizeof(Object_140160410));
    }
    return pThis;
}
