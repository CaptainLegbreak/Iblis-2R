extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

class Allocator_140605B70
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

extern const char g_0000000141632330[];   // 0x0000000141632330
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

void sub_0000000140135760();   // 0x0000000140135760
void sub_00000001415222E0();   // 0x00000001415222E0
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

struct Base_1405FEA90
{
    char unk0x00[0x168];
    // 0x00000001405FEA90
    ~Base_1405FEA90();
};

struct Object_140605B70
{
    const void* pVtbl;                      // 0x000
    char pad8[0x51 - 0x08];
    bool bCounted;                          // 0x051
    char pad52[0x190 - 0x52];
    void* p190;                             // 0x190
};

struct Initializer_0000000140605B70
{
    Initializer_0000000140605B70()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

// Destructor: drops the shared counter when the object was counted, frees its buffer at 0x190 and runs the
// base destructor.
// 0x0000000140605B70
void sub_0000000140605B70(char* pThis)
{
    Object_140605B70* pObject = (Object_140605B70*)pThis;
    pObject->pVtbl = g_0000000141632330;
    if (pObject->bCounted)
    {
        static Initializer_0000000140605B70 s_tInit;
        --*(int*)g_0000000141E9ACD0;
    }
    if (pObject->p190)
        reinterpret_cast<Allocator_140605B70*>((char*)&g_0000000141998D18)->Free(pObject->p190);
    ((Base_1405FEA90*)pThis)->~Base_1405FEA90();
}
