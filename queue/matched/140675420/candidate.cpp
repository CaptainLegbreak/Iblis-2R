extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

class Allocator_140675420
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

extern const char g_000000014171E4A0[];   // 0x000000014171E4A0
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0

void sub_00000001401619A0();   // 0x00000001401619A0
void sub_00000001415B0A60();   // 0x00000001415B0A60
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

struct Base_14066E3D0
{
    char unk0x00[0x168];
    // 0x000000014066E3D0
    ~Base_14066E3D0();
};

struct Object_140675420
{
    const void* pVtbl;                      // 0x000
    char pad8[0x51 - 0x08];
    bool bCounted;                          // 0x051
    char pad52[0x190 - 0x52];
    void* p190;                             // 0x190
};

struct Initializer_0000000140675420
{
    Initializer_0000000140675420()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

// Destructor: drops the shared counter when the object was counted, frees its buffer at 0x190 and runs the
// base destructor.
// 0x0000000140675420
void sub_0000000140675420(char* pThis)
{
    Object_140675420* pObject = (Object_140675420*)pThis;
    pObject->pVtbl = g_000000014171E4A0;
    if (pObject->bCounted)
    {
        static Initializer_0000000140675420 s_tInit;
        --*(int*)g_0000000141F8A0E0;
    }
    if (pObject->p190)
        reinterpret_cast<Allocator_140675420*>((char*)&g_0000000141A87F18)->Free(pObject->p190);
    ((Base_14066E3D0*)pThis)->~Base_14066E3D0();
}
