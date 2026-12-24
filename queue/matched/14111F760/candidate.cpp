extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Message_0000000141175800
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18

    __forceinline Message_0000000141175800() : pVtbl(g_00000001417CBD98), internal_metadata(0)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Message_0000000141175800()
    {
        pVtbl = g_00000001417CBD98;
        sub_0000000140A7CCF0(&internal_metadata);
        pVtbl = g_000000014176C5F0;
    }
    void set_18(unsigned int n) { *(unsigned int*)&has_bits |= 1; f_18 = n; }
};
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417E5868[];   // 0x00000001417E5868
struct Deletable_0000000140714120;
void sub_000000014124E410(Deletable_0000000140714120* pMessage);   // 0x000000014124E410
struct Repeated_14111F760
{
    void* pElements;                                // 0x00
    int nSize;                                      // 0x08
    int nAllocated;                                 // 0x0C
    int nCapacity;                                  // 0x10

    __forceinline Repeated_14111F760() : pElements(0), nSize(0), nAllocated(0), nCapacity(0) {}
};
struct Message_000000014124EF00
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    ProtoString_1413B9650* f_18;                    // 0x18
    Message_0000000141175800* f_20;                 // 0x20
    Message_0000000141175800* f_28;                 // 0x28
    Repeated_14111F760 f_30;                                // 0x30
    unsigned long long f_48;                        // 0x48

    static Message_000000014124EF00* default_instance_;   // 0x0000000141E10118

    __forceinline Message_000000014124EF00(const Message_000000014124EF00& t) : pVtbl(g_00000001417E5868), internal_metadata(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        f_18 = g_0000000141DEAF58;
        f_20 = nullptr;
        f_28 = nullptr;
        f_48 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(t);
    }
    __forceinline ~Message_000000014124EF00() { sub_000000014124E410((Deletable_0000000140714120*)this); }
    void MergeFrom(const Message_000000014124EF00& from);   // 0x000000014124EF00
    __forceinline const Message_0000000141175800& first() const { return f_20 != nullptr ? *f_20 : *default_instance_->f_20; }
    __forceinline const Message_0000000141175800& second() const { return f_28 != nullptr ? *f_28 : *default_instance_->f_28; }
};
struct Argument_14111F8F0;
struct Event_14111F8F0
{
    void Broadcast(Argument_14111F8F0& tA, Argument_14111F8F0& tB, Argument_14111F8F0& tC, Argument_14111F8F0& tD);   // 0x000000014111F8F0
};
struct Iterator_14111F760
{
    Message_000000014124EF00** pp;

    __forceinline Iterator_14111F760(Message_000000014124EF00** p) : pp(p) {}

    __forceinline Message_000000014124EF00& operator*() const { return **pp; }
    __forceinline Iterator_14111F760& operator++() { ++pp; return *this; }
    __forceinline bool operator!=(const Iterator_14111F760& t) const { return pp != t.pp; }
};
struct Notice_14111F760
{
    char aUnknown00[0x18];
    Message_000000014124EF00** pElements;           // 0x18
    int nSize;                                      // 0x20

    __forceinline Iterator_14111F760 begin() const { return Iterator_14111F760(pElements); }
    __forceinline Iterator_14111F760 end() const { return Iterator_14111F760(pElements + nSize); }
};
struct Owner_14111F760
{
    char aUnknown00[0x28];
    Event_14111F8F0 tEvent;                         // 0x28

    void sub_000000014111F760(void* pUnused, const Notice_14111F760& tNotice);
};

// Tells the listeners of each entry of the notice: its two accounts, its text and its list.
// 0x000000014111F760
void Owner_14111F760::sub_000000014111F760(void* pUnused, const Notice_14111F760& tNotice)
{
    Message_0000000141175800 tFirst;
    Message_0000000141175800 tSecond;
    for (const Message_000000014124EF00& tOne : tNotice)
    {
        Message_000000014124EF00 tEntry(tOne);
        tFirst.set_18(tEntry.first().f_18);
        tSecond.set_18(tEntry.second().f_18);
        tEvent.Broadcast((Argument_14111F8F0&)tFirst, (Argument_14111F8F0&)tSecond, (Argument_14111F8F0&)*tEntry.f_18, (Argument_14111F8F0&)tEntry.f_30);
    }
}
