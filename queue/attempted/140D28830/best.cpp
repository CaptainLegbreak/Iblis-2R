void sub_000000014066E3D0(char* pThis);   // 0x000000014066E3D0
// iblis: differs the tree defines it as the base destructor; called here as a plain function on the base part
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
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
#define g_Allocator_140D28830 (*reinterpret_cast<IAllocator_00000001415B6610*>(g_0000000141A87F18))

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct Element_140D2CB70;
struct Array_140D2CB70;
void sub_0000000140D2CB70(Array_140D2CB70* pArray);   // 0x0000000140D2CB70

extern void* g_000000014179D3B8[];   // 0x000000014179D3B8
extern void* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
extern bool g_0000000141DEAAD8;   // 0x0000000141DEAAD8

struct Item_140D28830
{
    char aData[0x28];
    ~Item_140D28830();   // 0x000000014005CBF0
};

struct Items_140D28830
{
    Item_140D28830 a[3];
};

// A string whose top capacity bit (read as a negative capacity) marks storage it does not own.
struct String_140D28830
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    void Reset()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_140D28830
{
    void** pVtbl;                           // 0x0000
    char aBase[0x168 - 0x8];                // (destroyed by 14066E3D0)
    Items_140D28830 tItems;                 // 0x0168
    char pad1E0[0x360 - 0x1E0];
    char tArray[0x18];                      // 0x0360 (destroyed by 140D2CB70)
    char pad378[0x6CC0 - 0x378];
    String_140D28830 tFirst;                // 0x6CC0
    char pad6CD8[0x6CE8 - 0x6CD8];
    String_140D28830 tSecond;               // 0x6CE8
};

// Scalar deleting destructor: shuts down through the game's global state, clears the global instance pointer and its
// flag, frees the two strings, destroys the array at 0x360, the three items (last first), the base, then frees the
// 0x6D00-byte object when asked (sized when flag 4 is set).
// 0x0000000140D28830
Object_140D28830* sub_0000000140D28830(Object_140D28830* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014179D3B8;
    sub_000000014085BA30();
    g_0000000141DEAAD0 = nullptr;
    g_0000000141DEAAD8 = false;
    pThis->tSecond.Reset();
    pThis->tFirst.Release();
    sub_0000000140D2CB70(reinterpret_cast<Array_140D2CB70*>(pThis->tArray));
    pThis->tItems.~Items_140D28830();
    sub_000000014066E3D0((char*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            g_Allocator_140D28830.Free(pThis);
        else
            sub_000000014005F410(pThis, 0x6D00);
    }
    return pThis;
}
