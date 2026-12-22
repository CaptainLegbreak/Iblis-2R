extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

extern const char g_00000001417D4FC0[];   // 0x00000001417D4FC0
extern const char g_00000001417D5408[];   // 0x00000001417D5408

struct Message_00000001411D5DE0;
struct Second_141119900;

struct Message_00000001411D5DE0
{
    void MergeFrom(const Message_00000001411D5DE0& from);   // 0x00000001411D5DE0
    const void* pVtbl;                      // 0x00
    void* internal_metadata;                // 0x08
    void* p10;                              // 0x10
    void* f_18;                             // 0x18
    int f_20;                               // 0x20
    Message_00000001411D5DE0(const Message_00000001411D5DE0& tOther) : pVtbl(g_00000001417D4FC0), internal_metadata(0), p10(0), f_18(0), f_20(0)
    {
        MergeFrom(tOther);
    }
};

struct MessageBase_141119900
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    MessageBase_141119900() : pMetadata(0) {}
};

struct Vtable_141119900 : MessageBase_141119900
{
    Vtable_141119900() { pVtbl = g_00000001417D5408; _ReadWriteBarrier(); }
};

struct Repeated_141119900
{
    void* p00;
    void* p08;
    int n10;
    Repeated_141119900() : p00(0), p08(0), n10(0) {}
};

struct Second_141119900 : Vtable_141119900
{
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    Repeated_141119900 tRepeated;           // 0x38
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void MergeFrom(const Second_141119900& from);   // 0x00000001411D4940
    Second_141119900(const Second_141119900& tOther)
    {
        p10 = 0;
        p18 = 0;
        p20 = 0;
        p28 = 0;
        p30 = 0;
        p50 = 0;
        p58 = 0;
        MergeFrom(tOther);
    }
};

struct Pair_141119900
{
    Message_00000001411D5DE0 tFirst;                 // 0x00
    Second_141119900 tSecond;               // 0x28
};

// Copy-constructs both halves: clears each and copies the other's contents into it.
// 0x0000000141119900
Pair_141119900* sub_0000000141119900(Pair_141119900* pThis, const Pair_141119900* pOther)
{
    new (&pThis->tFirst) Message_00000001411D5DE0(pOther->tFirst);
    new (&pThis->tSecond) Second_141119900(pOther->tSecond);
    return pThis;
}
