struct GlobalAllocator_1405A25B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct sub_0000000140104820_Buffer
{
    char aData[0x18];
};
void sub_0000000140104820(sub_0000000140104820_Buffer* pBuffer);   // 0x0000000140104820

// One of the object's buffers; its destructor is 0x140104820, inlined here as a call.
struct Buffer_14085F7C0 : sub_0000000140104820_Buffer
{
    __forceinline ~Buffer_14085F7C0() { sub_0000000140104820(this); }
};

// The engine array; storage it does not own (negative capacity) is never freed.
struct Array_14085F7C0
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Array_14085F7C0()
    {
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<GlobalAllocator_1405A25B0*>(&g_0000000141D0CEA0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Object_14085F7C0
{
    void* pUnknown00;                       // 0x00
    Array_14085F7C0 tFirst;                 // 0x08
    Array_14085F7C0 tSecond;                // 0x20
    Buffer_14085F7C0 aFirstBuffers[3];      // 0x38
    Buffer_14085F7C0 aSecondBuffers[3];     // 0x80

    ~Object_14085F7C0();
};

// 0x000000014085F7C0
Object_14085F7C0::~Object_14085F7C0()
{
}
