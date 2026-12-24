extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
struct String_1400357E0
{
    char* pData; unsigned long long nSize, nCapacity; char buffer[16];
    String_1400357E0() { pData = buffer; nSize = 0;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (nSize) { _ReadWriteBarrier(); }
nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const String_1400357E0&);
    String_1400357E0(const char* pText, unsigned long long nLength);
};
void sub_000000014005CDB0(String_1400357E0*, const char*, unsigned long long); // 0x000000014005CDB0
inline String_1400357E0::String_1400357E0(const String_1400357E0& other) { sub_000000014005CDB0(this, other.pData, other.nSize); }
inline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }

template<class T> struct Optional_140BB3A30
{
    union { T value; };
    bool engaged;
    Optional_140BB3A30(const Optional_140BB3A30& other) : engaged(other.engaged) { if (engaged) new(&value) T(other.value); }
};

struct Text_140BB3A30 { const char* pText; unsigned long long nLength; };

struct Limits_140BB3A30
{
    Optional_140BB3A30<unsigned long long> id;          // 0x00
    Optional_140BB3A30<String_1400357E0> name;          // 0x10
};

struct Object_140BB3A30
{
    int nKind;                                          // 0x00
    void* pOwner;                                       // 0x08 (not set here)
    String_1400357E0 text;                              // 0x10
    Limits_140BB3A30 first;                             // 0x38
    Limits_140BB3A30 second;                            // 0x78
    String_1400357E0 label;                             // 0xB8
    void* pExtra;                                       // 0xE0
    bool bFlag;                                         // 0xE8
    bool bOther;                                        // 0xE9

    Object_140BB3A30(void* pUnused, const Text_140BB3A30& tLabel, bool bFlag, bool bOther,
                     const Limits_140BB3A30& tFirst, const Limits_140BB3A30& tSecond);
};

// Inferred: a kind-14 record built from its label, two optional limit pairs and two flags.
// 0x0000000140BB3A30
Object_140BB3A30::Object_140BB3A30(void* pUnused, const Text_140BB3A30& tLabel, bool bFlag, bool bOther,
                                   const Limits_140BB3A30& tFirst, const Limits_140BB3A30& tSecond)
    : nKind(14), first(tFirst), second(tSecond), label(tLabel.pText, tLabel.nLength), pExtra(0), bFlag(bFlag), bOther(bOther)
{
}
