#include <intrin.h>
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_0000000141703EF8[];   // 0x0000000141703EF8
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct ListHead_14121FF00
{
    void* p00;                          // 0x00
    ListHead_14121FF00* pPrev;          // 0x08
    ListHead_14121FF00* pNext;          // 0x10
    bool b18;                           // 0x18
    void* p20;                          // 0x20

    ListHead_14121FF00() : p00(0), pPrev(this), pNext(this), b18(false), p20(0) {}
};

struct MsgBase_14121FF00
{
    const void* pVtbl;                  // 0x00
    ListHead_14121FF00 tHead;           // 0x08
    unsigned long long n30;             // 0x30

    MsgBase_14121FF00() : pVtbl(g_0000000141703EF8), n30(0)
    {
        ::google::protobuf::internal::GetEmptyString();
    }
};

// A protobuf message with a list head, three string fields and six other 8-byte fields.
struct Msg_000000014121FF00 : MsgBase_14121FF00
{
    void* p38;                          // 0x38
    void* p40;                          // 0x40
    void* p48;                          // 0x48
    void* p50;                          // 0x50
    ProtoString_14132B2C0* pFirst;      // 0x58
    ProtoString_14132B2C0* pSecond;     // 0x60
    ProtoString_14132B2C0* pThird;      // 0x68
    void* p70;                          // 0x70
    void* p78;                          // 0x78

    Msg_000000014121FF00()
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        p38 = 0;
        _ReadWriteBarrier();
        pFirst = pEmpty;
        pSecond = pEmpty;
        pThird = pEmpty;
        p40 = 0;
        p48 = 0;
        p50 = 0;
        p70 = 0;
        p78 = 0;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x000000014121FF00
Msg_000000014121FF00* sub_000000014121FF00()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_000000014121FF00), 0x10);
    return pMemory ? new (pMemory) Msg_000000014121FF00() : 0;
}
