#include <intrin.h>

struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80
// iblis: differs called here through its Free slot; the other units name it by the slot they call

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* a1, int a2, void* a3);   // 0x0000000140A15F10
extern Registry_140A15F10 g_0000000141D0C9E8;   // 0x0000000141D0C9E8
extern const char g_0000000141761930[];   // 0x0000000141761930

// An array on the renderer's own allocator.
struct Array_1409CA400
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    ~Array_1409CA400()
    {
        if (nCapacity >= 0)
        {
            g_0000000141F25B80->Free(pData);
            pData = nullptr;
        }
    }
};

// A block freed through the installed free hook, or the default free.
struct Block_1409CA400
{
    void* pMemory;                          // 0x00

    ~Block_1409CA400()
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, 0);
            else
                sub_00000001407E3030(pMemory, 0);
            pMemory = nullptr;
        }
    }
};

struct Callback_1409CCAB0
{
    void (*pfnCall)(void* pContext);        // 0x00
    void* pContext;                         // 0x08
};
struct Callbacks_1409CCAB0;
void sub_00000001409CCAB0(Callbacks_1409CCAB0* pCallbacks);   // 0x00000001409CCAB0
struct Callbacks_1409CCAB0
{
    Callback_1409CCAB0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    void RunAll()
    {
        for (Callback_1409CCAB0* pIt = pData, *pEnd = pData + nCount; pIt != pEnd; ++pIt)
        {
            if (pIt->pContext)
                pIt->pfnCall(pIt->pContext);
        }
        nCount = 0;
    }
    ~Callbacks_1409CCAB0() { sub_00000001409CCAB0(this); }
};

struct CallbackList_1409CCA40;
void sub_00000001409CCA40(CallbackList_1409CCA40* pList);   // 0x00000001409CCA40
struct CallbackList_1409CCA40
{
    Callback_1409CCAB0* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    ~CallbackList_1409CCA40() { sub_00000001409CCA40(this); }
};

struct PointerArray_1409CC9D0;
void sub_00000001409CC9D0(PointerArray_1409CC9D0* pArray);   // 0x00000001409CC9D0
struct PointerArray_1409CC9D0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~PointerArray_1409CC9D0() { sub_00000001409CC9D0(this); }
};

// A resource handed back to the registry (kind 0x1B) when its owner goes.
struct Resource_1409CA400
{
    void* pObject;                          // 0x00
    void* p08;
    void* p10;

    ~Resource_1409CA400()
    {
        if (pObject)
            sub_0000000140A15F10(&g_0000000141D0C9E8, 0x1B, pObject);
    }
};

struct Object_1409C94B0
{
    const void* pVtbl;                      // 0x000
    void* p08;
    Array_1409CA400 tArray10;               // 0x010
    char pad28[0x60 - 0x28];
    Block_1409CA400 tBlock60;               // 0x060
    void* p68;
    Block_1409CA400 tBlock70;               // 0x070
    void* p78;
    Callbacks_1409CCAB0 tCallbacks80;       // 0x080
    CallbackList_1409CCA40 tCallbacks98;    // 0x098
    char padB0[0xD0 - 0xB0];
    Resource_1409CA400 tResourceD0;        // 0x0D0
    Resource_1409CA400 tResourceE8;        // 0x0E8
    Resource_1409CA400 tResource100;        // 0x100
    Resource_1409CA400 tResource118;        // 0x118
    Resource_1409CA400 tResource130;        // 0x130
    Resource_1409CA400 tResource148;        // 0x148
    Resource_1409CA400 tResource160;        // 0x160
    Resource_1409CA400 tResource178;        // 0x178
    char pad190[0x1A8 - 0x190];
    PointerArray_1409CC9D0 tPointers1A8;    // 0x1A8

    ~Object_1409C94B0();
};

// Runs and forgets the pending callbacks, then destroys the members.
// 0x00000001409CA400
Object_1409C94B0::~Object_1409C94B0()
{
    pVtbl = g_0000000141761930;
    _ReadWriteBarrier();    // non-original: keeps the store ahead of the loads, as link-time code generation did
    tCallbacks80.RunAll();
}
