struct GlobalAllocator_140533C80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct sub_00000001400E8170_Buffer
{
    char aData[0x18];
};
void sub_00000001400E8170(sub_00000001400E8170_Buffer* pBuffer);   // 0x00000001400E8170

// One of the object's buffers; its destructor is 0x1400E8170, inlined here as a call.
struct Buffer_1407EE570 : sub_00000001400E8170_Buffer
{
    __forceinline ~Buffer_1407EE570() { sub_00000001400E8170(this); }
};

// The engine array; storage it does not own (negative capacity) is never freed.
struct Array_1407EE570
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Array_1407EE570()
    {
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<GlobalAllocator_140533C80*>(&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
};

struct Object_1407EE570
{
    void* pUnknown00;                       // 0x00
    Array_1407EE570 tFirst;                 // 0x08
    Array_1407EE570 tSecond;                // 0x20
    Buffer_1407EE570 aFirstBuffers[3];      // 0x38
    Buffer_1407EE570 aSecondBuffers[3];     // 0x80

    ~Object_1407EE570();
};

// 0x00000001407EE570
Object_1407EE570::~Object_1407EE570()
{
}
