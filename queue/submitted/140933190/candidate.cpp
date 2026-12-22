struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Object_1409B4C60
{
    const void* pVtable;                    // 0x00

    ~Object_1409B4C60();   // 0x00000001409B4C60
};
extern const char g_00000001417615F8[];   // 0x00000001417615F8

struct Array_140933190
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    __forceinline void Clear()
    {
        nSize = 0;
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Value_140933190
{
    const void* pVtable;                    // 0x00
    char aUnk08[0x178 - 0x30];
    Array_140933190 tArray;                 // 0x150

    // The destructor the compiler made in the original.
    __forceinline void Destroy()
    {
        pVtable = g_00000001417615F8;
        tArray.Clear();
        reinterpret_cast<Object_1409B4C60*>(this)->~Object_1409B4C60();
    }
};

struct Object_140933190
{
    char aUnk00[0x28];
    Value_140933190 tValue;                 // 0x28
};

// Destroys the node's value and frees the node.
// 0x0000000140933190
void sub_0000000140933190(void* pUnused, Object_140933190* pObject)
{
    pObject->tValue.Destroy();
    sub_0000000140BB4BD0()->Free(pObject);
}
