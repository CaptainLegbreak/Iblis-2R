extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

extern const char g_00000001416E77F8[];   // 0x00000001416E77F8
extern const char g_00000001416E7E20[];   // 0x00000001416E7E20

struct Message_0000000141151610;
struct Second_1410952B0;

struct Message_0000000141151610
{
    void MergeFrom(const Message_0000000141151610& from);   // 0x0000000141151610
    const void* pVtbl;                      // 0x00
    void* internal_metadata;                // 0x08
    void* p10;                              // 0x10
    void* f_18;                             // 0x18
    int f_20;                               // 0x20
    Message_0000000141151610(const Message_0000000141151610& tOther) : pVtbl(g_00000001416E77F8), internal_metadata(0), p10(0), f_18(0), f_20(0)
    {
        MergeFrom(tOther);
    }
};

struct MessageBase_1410952B0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    MessageBase_1410952B0() : pMetadata(0) {}
};

struct Vtable_1410952B0 : MessageBase_1410952B0
{
    Vtable_1410952B0() { pVtbl = g_00000001416E7E20; _ReadWriteBarrier(); }
};

struct Repeated_1410952B0
{
    void* p00;
    void* p08;
    int n10;
    Repeated_1410952B0() : p00(0), p08(0), n10(0) {}
};

struct Second_1410952B0 : Vtable_1410952B0
{
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    Repeated_1410952B0 tRepeated;           // 0x38
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void MergeFrom(const Second_1410952B0& from);   // 0x0000000141150170
    Second_1410952B0(const Second_1410952B0& tOther)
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

struct Pair_1410952B0
{
    Message_0000000141151610 tFirst;                 // 0x00
    Second_1410952B0 tSecond;               // 0x28
};

// Copy-constructs both halves: clears each and copies the other's contents into it.
// 0x00000001410952B0
Pair_1410952B0* sub_00000001410952B0(Pair_1410952B0* pThis, const Pair_1410952B0* pOther)
{
    new (&pThis->tFirst) Message_0000000141151610(pOther->tFirst);
    new (&pThis->tSecond) Second_1410952B0(pOther->tSecond);
    return pThis;
}
