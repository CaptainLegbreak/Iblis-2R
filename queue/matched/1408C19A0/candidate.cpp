struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Object_140942010
{
    const void* pVtable;                    // 0x00

    ~Object_140942010();   // 0x0000000140942010
};
extern const char g_0000000141674810[];   // 0x0000000141674810

struct Array_1408C19A0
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
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Value_1408C19A0
{
    const void* pVtable;                    // 0x00
    char aUnk08[0x170 - 0x30];
    Array_1408C19A0 tArray;                 // 0x148

    // The destructor the compiler made in the original.
    __forceinline void Destroy()
    {
        pVtable = g_0000000141674810;
        tArray.Clear();
        reinterpret_cast<Object_140942010*>(this)->~Object_140942010();
    }
};

struct Object_1408C19A0
{
    char aUnk00[0x28];
    Value_1408C19A0 tValue;                 // 0x28
};

// Destroys the node's value and frees the node.
// 0x00000001408C19A0
void sub_00000001408C19A0(void* pUnused, Object_1408C19A0* pObject)
{
    pObject->tValue.Destroy();
    sub_0000000140B3AC60()->Free(pObject);
}
