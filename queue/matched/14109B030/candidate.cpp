extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Message_00000001410F1350
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18

    __forceinline Message_00000001410F1350() : pVtbl(g_00000001416DE3E8), internal_metadata(0)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Message_00000001410F1350()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&internal_metadata);
        pVtbl = g_000000014167F0C8;
    }
    void set_18(unsigned int n) { *(unsigned int*)&has_bits |= 1; f_18 = n; }
};
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_00000001416F8190[];   // 0x00000001416F8190
struct Deletable_00000001406A4420;
void sub_00000001411C9A70(Deletable_00000001406A4420* pMessage);   // 0x00000001411C9A70
struct Repeated_14109B030
{
    void* pElements;                                // 0x00
    int nSize;                                      // 0x08
    int nAllocated;                                 // 0x0C
    int nCapacity;                                  // 0x10

    __forceinline Repeated_14109B030() : pElements(0), nSize(0), nAllocated(0), nCapacity(0) {}
};
struct Message_00000001411CA560
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    ProtoString_14132B2C0* f_18;                    // 0x18
    Message_00000001410F1350* f_20;                 // 0x20
    Message_00000001410F1350* f_28;                 // 0x28
    Repeated_14109B030 f_30;                                // 0x30
    unsigned long long f_48;                        // 0x48

    static Message_00000001411CA560* default_instance_;   // 0x0000000141D20ED8

    __forceinline Message_00000001411CA560(const Message_00000001411CA560& t) : pVtbl(g_00000001416F8190), internal_metadata(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        f_18 = g_0000000141CFBD30;
        f_20 = nullptr;
        f_28 = nullptr;
        f_48 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(t);
    }
    __forceinline ~Message_00000001411CA560() { sub_00000001411C9A70((Deletable_00000001406A4420*)this); }
    void MergeFrom(const Message_00000001411CA560& from);   // 0x00000001411CA560
    __forceinline const Message_00000001410F1350& first() const { return f_20 != nullptr ? *f_20 : *default_instance_->f_20; }
    __forceinline const Message_00000001410F1350& second() const { return f_28 != nullptr ? *f_28 : *default_instance_->f_28; }
};
struct Argument_14109B1C0;
struct Event_14109B1C0
{
    void Broadcast(Argument_14109B1C0& tA, Argument_14109B1C0& tB, Argument_14109B1C0& tC, Argument_14109B1C0& tD);   // 0x000000014109B1C0
};
struct Iterator_14109B030
{
    Message_00000001411CA560** pp;

    __forceinline Iterator_14109B030(Message_00000001411CA560** p) : pp(p) {}

    __forceinline Message_00000001411CA560& operator*() const { return **pp; }
    __forceinline Iterator_14109B030& operator++() { ++pp; return *this; }
    __forceinline bool operator!=(const Iterator_14109B030& t) const { return pp != t.pp; }
};
struct Notice_14109B030
{
    char aUnknown00[0x18];
    Message_00000001411CA560** pElements;           // 0x18
    int nSize;                                      // 0x20

    __forceinline Iterator_14109B030 begin() const { return Iterator_14109B030(pElements); }
    __forceinline Iterator_14109B030 end() const { return Iterator_14109B030(pElements + nSize); }
};
struct Owner_14109B030
{
    char aUnknown00[0x28];
    Event_14109B1C0 tEvent;                         // 0x28

    void sub_000000014109B030(void* pUnused, const Notice_14109B030& tNotice);
};

// Tells the listeners of each entry of the notice: its two accounts, its text and its list.
// 0x000000014109B030
void Owner_14109B030::sub_000000014109B030(void* pUnused, const Notice_14109B030& tNotice)
{
    Message_00000001410F1350 tFirst;
    Message_00000001410F1350 tSecond;
    for (const Message_00000001411CA560& tOne : tNotice)
    {
        Message_00000001411CA560 tEntry(tOne);
        tFirst.set_18(tEntry.first().f_18);
        tSecond.set_18(tEntry.second().f_18);
        tEvent.Broadcast((Argument_14109B1C0&)tFirst, (Argument_14109B1C0&)tSecond, (Argument_14109B1C0&)*tEntry.f_18, (Argument_14109B1C0&)tEntry.f_30);
    }
}
