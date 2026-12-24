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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs verified initializer returns the default pointer; this caller discards it.
extern ProtoString_14132B2C0* g_0000000141CFBD30; // 0x0000000141CFBD30
extern const char g_0000000141662B08[]; // 0x141662B08
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct UnknownFieldSet_1406D5810
{
    void* pFields;
    UnknownFieldSet_1406D5810() : pFields(nullptr) {}
};
struct Repeated_1406D5810_30
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_1406D5810_30() : pElements(0), n08(0), n0C(0), n10(0) {}
};
struct Message_1406D5810
{
    const void* pVtbl;
    UnknownFieldSet_1406D5810 tUnknownFields;
    unsigned int aHasBits[1];
    int nCachedSize;
    ProtoString_14132B2C0* p18;
    ProtoString_14132B2C0* p20;
    void* p28;
    Repeated_1406D5810_30 tRepeated30;
    Message_1406D5810() : pVtbl(g_0000000141662B08) { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        _ReadWriteBarrier();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = pEmpty;
        p20 = pEmpty;
        p28 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};
// 0x00000001406D5810
Message_1406D5810* sub_00000001406D5810() { return new Message_1406D5810; }
