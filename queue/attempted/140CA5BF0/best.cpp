void sub_00000001405FEA90(char* pThis);   // 0x00000001405FEA90
// iblis: differs the tree defines it as the base destructor; called here as a plain function on the base part
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
#define g_Allocator_140CA5BF0 (*reinterpret_cast<IAllocator_0000000141527E90*>(g_0000000141998D18))

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Element_140CA9F30;
struct Array_140CA9F30;
void sub_0000000140CA9F30(Array_140CA9F30* pArray);   // 0x0000000140CA9F30

extern void* g_00000001416AFE68[];   // 0x00000001416AFE68
extern void* g_0000000141CFB8C8;   // 0x0000000141CFB8C8
extern bool g_0000000141CFB8D0;   // 0x0000000141CFB8D0

struct Item_140CA5BF0
{
    char aData[0x28];
    ~Item_140CA5BF0();   // 0x000000014005CC00
};

struct Items_140CA5BF0
{
    Item_140CA5BF0 a[3];
};

// A string whose top capacity bit (read as a negative capacity) marks storage it does not own.
struct String_140CA5BF0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    void Reset()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_140CA5BF0
{
    void** pVtbl;                           // 0x0000
    char aBase[0x168 - 0x8];                // (destroyed by 1405FEA90)
    Items_140CA5BF0 tItems;                 // 0x0168
    char pad1E0[0x360 - 0x1E0];
    char tArray[0x18];                      // 0x0360 (destroyed by 140CA9F30)
    char pad378[0x6CC0 - 0x378];
    String_140CA5BF0 tFirst;                // 0x6CC0
    char pad6CD8[0x6CE8 - 0x6CD8];
    String_140CA5BF0 tSecond;               // 0x6CE8
};

// Scalar deleting destructor: shuts down through the game's global state, clears the global instance pointer and its
// flag, frees the two strings, destroys the array at 0x360, the three items (last first), the base, then frees the
// 0x6D00-byte object when asked (sized when flag 4 is set).
// 0x0000000140CA5BF0
Object_140CA5BF0* sub_0000000140CA5BF0(Object_140CA5BF0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416AFE68;
    sub_00000001407EA880();
    g_0000000141CFB8C8 = nullptr;
    g_0000000141CFB8D0 = false;
    pThis->tSecond.Reset();
    pThis->tFirst.Release();
    sub_0000000140CA9F30(reinterpret_cast<Array_140CA9F30*>(pThis->tArray));
    pThis->tItems.~Items_140CA5BF0();
    sub_00000001405FEA90((char*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            g_Allocator_140CA5BF0.Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x6D00);
    }
    return pThis;
}
