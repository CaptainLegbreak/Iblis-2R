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
extern const char g_00000001417E5868[]; // 0x00000001417E5868
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct UnknownFieldSet_14124E4F0
{
    void* pFields;
    UnknownFieldSet_14124E4F0() : pFields(nullptr) {}
};
struct Repeated_14124E4F0
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_14124E4F0() : pElements(0), n08(0), n0C(0), n10(0) {}
};
struct Message_14124E4F0
{
    const void* pVtbl;
    UnknownFieldSet_14124E4F0 tUnknownFields;
    unsigned int aHasBits[1];
    int nCachedSize;
    ProtoString_1413B9650* p18;
    void* p20;
    void* p28;
    Repeated_14124E4F0 tRepeated30;
    void* p48;
    Message_14124E4F0() : pVtbl(g_00000001417E5868) { SharedCtor(); }
    void SharedCtor()
    {
        sub_0000000140713320();
        _ReadWriteBarrier();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = pEmpty;
        p20 = 0;
        p28 = 0;
        p48 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
// 0x000000014124E4F0
Message_14124E4F0* sub_000000014124E4F0() { return new Message_14124E4F0; }
