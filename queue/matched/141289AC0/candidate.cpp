#include <intrin.h>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320(); // 0x0000000140713320
// iblis: differs verified initializer returns the default pointer; this caller discards it.
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_1417EDB58[]; // 0x1417EDB58
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct UnknownFieldSet_141289AC0
{
    void* pFields;
    UnknownFieldSet_141289AC0() : pFields(nullptr) {}
};
struct Repeated_141289AC0
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_141289AC0() : pElements(0), n08(0), n0C(0), n10(0) {}
};
struct Message_141289AC0
{
    const void* pVtbl;
    UnknownFieldSet_141289AC0 tUnknownFields;
    unsigned int aHasBits[1];
    int nCachedSize;
    void* p18;                              // 0x18
    Repeated_141289AC0 tRepeated;           // 0x20
    ProtoString_1413B9650* p38;             // 0x38
    ProtoString_1413B9650* p40;             // 0x40
    ProtoString_1413B9650* p48;             // 0x48
    bool b50;                               // 0x50
    Message_141289AC0() : pVtbl(g_1417EDB58) { SharedCtor(); }
    void SharedCtor()
    {
        sub_0000000140713320();
        _ReadWriteBarrier();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p38 = pEmpty;
        p40 = pEmpty;
        p48 = pEmpty;
        p18 = 0;
        b50 = false;
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
// 0x0000000141289AC0
Message_141289AC0* sub_0000000141289AC0() { return new Message_141289AC0; }
