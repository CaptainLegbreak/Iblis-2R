extern const char g_00000001417CAF78[];   // 0x00000001417CAF78
void sub_0000000140713320();   // 0x0000000140713320

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// A protobuf message with one pointer field.
struct Message_141189D30
{
    Message_141189D30() : pVtbl(g_00000001417CAF78), pMetadata(0)
    {
        sub_0000000140713320();
        pField = 0;
        nCachedSize = 0;
    }

    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    void* pField;                           // 0x10
    void* pUnused18;                        // 0x18
    int nCachedSize;                        // 0x20
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// Allocates the message from the default allocator and constructs it empty.
// 0x0000000141189D30
Message_141189D30* sub_0000000141189D30()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return new (pAllocator->Alloc(0x28, 0x10)) Message_141189D30();
}
