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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417F15F8[];   // 0x00000001417F15F8
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct ListHead_1412A4A50
{
    void* p00;                          // 0x00
    ListHead_1412A4A50* pPrev;          // 0x08
    ListHead_1412A4A50* pNext;          // 0x10
    bool b18;                           // 0x18
    void* p20;                          // 0x20

    ListHead_1412A4A50() : p00(0), pPrev(this), pNext(this), b18(false), p20(0) {}
};

struct MsgBase_1412A4A50
{
    const void* pVtbl;                  // 0x00
    ListHead_1412A4A50 tHead;           // 0x08
    unsigned long long n30;             // 0x30

    MsgBase_1412A4A50() : pVtbl(g_00000001417F15F8), n30(0)
    {
        ::google::protobuf::internal::GetEmptyString();
    }
};

// A protobuf message with a list head, three string fields and six other 8-byte fields.
struct Msg_00000001412A4A50 : MsgBase_1412A4A50
{
    void* p38;                          // 0x38
    void* p40;                          // 0x40
    void* p48;                          // 0x48
    void* p50;                          // 0x50
    ProtoString_1413B9650* pFirst;      // 0x58
    ProtoString_1413B9650* pSecond;     // 0x60
    ProtoString_1413B9650* pThird;      // 0x68
    void* p70;                          // 0x70
    void* p78;                          // 0x78

    Msg_00000001412A4A50()
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
// 0x00000001412A4A50
Msg_00000001412A4A50* sub_00000001412A4A50()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_00000001412A4A50), 0x10);
    return pMemory ? new (pMemory) Msg_00000001412A4A50() : 0;
}
