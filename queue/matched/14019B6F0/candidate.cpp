#include <new>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};
void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address
extern const char g_000000014171E730[];   // 0x000000014171E730

struct Initializer_14019B6F0
{
    Initializer_14019B6F0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Peer_14019B6F0
{
    char unk0x000[0xDC4];
    int nValue;                             // 0xDC4
};
// An optional value: raw storage for the value, then the engaged flag. The value is constructed in place, so assigning a
// plain value goes through a temporary whose slot stays reserved in the frame.
struct OptionalInt_14019B6F0
{
    alignas(int) char aValue[sizeof(int)];     // 0x00
    bool bHasValue;                            // 0x04

    int& Get() { return *reinterpret_cast<int*>(aValue); }
    const int& Get() const { return *reinterpret_cast<const int*>(aValue); }

    OptionalInt_14019B6F0(int nValue)
    {
        new (&Get()) int(nValue);
        bHasValue = true;
    }

    OptionalInt_14019B6F0& operator=(const OptionalInt_14019B6F0& tOther)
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
extern OptionalInt_14019B6F0 g_0000000141E149B8;   // 0x0000000141E149B8

struct Object_14019B6F0
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x51 - 0x08];
    bool bCounted;                          // 0x051
    char unk0x052[0x170 - 0x52];
    Peer_14019B6F0* pPeer;                  // 0x170
    char unk0x178[0x188 - 0x178];
    char unk0x188[0x1E0 - 0x188];
};

// Deleting destructor: sets the class vtable, drops one from the count of open blocking panels when this one was counted,
// keeping its peer's value, destroys the base, then frees the object if asked.
// 0x000000014019B6F0
Object_14019B6F0* sub_000000014019B6F0(Object_14019B6F0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = (void**)g_000000014171E730;
    if (pThis->bCounted)
    {
        static Initializer_14019B6F0 s_tInit;
        --*(int*)g_0000000141F8A0E0;
        if (pThis->pPeer)
        {
            g_0000000141E149B8 = pThis->pPeer->nValue;
        }
    }
    ((Widget_14066E3D0*)pThis)->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, sizeof(Object_14019B6F0));
    }
    return pThis;
}
