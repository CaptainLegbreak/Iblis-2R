#include <intrin.h>

struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* a1, int a2, void* a3);   // 0x00000001409A3300
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
extern const char g_0000000141674740[];   // 0x0000000141674740

// An array on the renderer's own allocator.
struct Array_1409577F0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    ~Array_1409577F0()
    {
        if (nCapacity >= 0)
        {
            g_0000000141E36910->Free(pData);
            pData = nullptr;
        }
    }
};

// A block freed through the installed free hook, or the default free.
struct Block_1409577F0
{
    void* pMemory;                          // 0x00

    ~Block_1409577F0()
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, 0);
            else
                sub_0000000140771F10(pMemory, 0);
            pMemory = nullptr;
        }
    }
};

struct Callback_140959EA0
{
    void (*pfnCall)(void* pContext);        // 0x00
    void* pContext;                         // 0x08
};
struct Callbacks_140959EA0;
void sub_0000000140959EA0(Callbacks_140959EA0* pCallbacks);   // 0x0000000140959EA0
struct Callbacks_140959EA0
{
    Callback_140959EA0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    void RunAll()
    {
        for (Callback_140959EA0* pIt = pData, *pEnd = pData + nCount; pIt != pEnd; ++pIt)
        {
            if (pIt->pContext)
                pIt->pfnCall(pIt->pContext);
        }
        nCount = 0;
    }
    ~Callbacks_140959EA0() { sub_0000000140959EA0(this); }
};

struct CallbackList_140959E30;
void sub_0000000140959E30(CallbackList_140959E30* pList);   // 0x0000000140959E30
struct CallbackList_140959E30
{
    Callback_140959EA0* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    ~CallbackList_140959E30() { sub_0000000140959E30(this); }
};

struct PointerArray_140959DC0;
void sub_0000000140959DC0(PointerArray_140959DC0* pArray);   // 0x0000000140959DC0
struct PointerArray_140959DC0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~PointerArray_140959DC0() { sub_0000000140959DC0(this); }
};

// A resource handed back to the registry (kind 0x1B) when its owner goes.
struct Resource_1409577F0
{
    void* pObject;                          // 0x00
    void* p08;
    void* p10;

    ~Resource_1409577F0()
    {
        if (pObject)
            sub_00000001409A3300(&g_0000000141C1D818, 0x1B, pObject);
    }
};

struct Object_1409568A0
{
    const void* pVtbl;                      // 0x000
    void* p08;
    Array_1409577F0 tArray10;               // 0x010
    char pad28[0x60 - 0x28];
    Block_1409577F0 tBlock60;               // 0x060
    void* p68;
    Block_1409577F0 tBlock70;               // 0x070
    void* p78;
    Callbacks_140959EA0 tCallbacks80;       // 0x080
    CallbackList_140959E30 tCallbacks98;    // 0x098
    char padB0[0xD0 - 0xB0];
    Resource_1409577F0 tResourceD0;        // 0x0D0
    Resource_1409577F0 tResourceE8;        // 0x0E8
    Resource_1409577F0 tResource100;        // 0x100
    Resource_1409577F0 tResource118;        // 0x118
    Resource_1409577F0 tResource130;        // 0x130
    Resource_1409577F0 tResource148;        // 0x148
    Resource_1409577F0 tResource160;        // 0x160
    Resource_1409577F0 tResource178;        // 0x178
    char pad190[0x1A8 - 0x190];
    PointerArray_140959DC0 tPointers1A8;    // 0x1A8

    ~Object_1409568A0();
};

// Runs and forgets the pending callbacks, then destroys the members.
// 0x00000001409577F0
Object_1409568A0::~Object_1409568A0()
{
    pVtbl = g_0000000141674740;
    _ReadWriteBarrier();    // non-original: keeps the store ahead of the loads, as link-time code generation did
    tCallbacks80.RunAll();
}
