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
extern const char g_00000001417D5240[]; // 0x00000001417D5240
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct UnknownFieldSet_1411D6770
{
    void* pFields;
    UnknownFieldSet_1411D6770() : pFields(nullptr) {}
};
struct Repeated_1411D6770
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_1411D6770() : pElements(0), n08(0), n0C(0), n10(0) {}
};
struct Message_1411D6770
{
    const void* pVtbl;
    UnknownFieldSet_1411D6770 tUnknownFields;
    unsigned int aHasBits[1];
    int nCachedSize;
    void* p18;
    ProtoString_1413B9650* p20;
    ProtoString_1413B9650* p28;
    Repeated_1411D6770 tRepeated30;
    void* p48;
    int n50;
    Message_1411D6770() : pVtbl(g_00000001417D5240) { SharedCtor(); }
    void SharedCtor()
    {
        sub_0000000140713320();
        _ReadWriteBarrier();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = pEmpty;
        p28 = pEmpty;
        p18 = 0;
        n50 = 0;
        p48 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
// 0x00000001411D6770
Message_1411D6770* sub_00000001411D6770() { return new Message_1411D6770; }
