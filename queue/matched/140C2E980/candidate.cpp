extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
struct String_140035890
{
    char* pData; unsigned long long nSize, nCapacity; char buffer[16];
    String_140035890() { pData = buffer; nSize = 0;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (nSize) { _ReadWriteBarrier(); }
nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const String_140035890&);
    String_140035890(const char* pText, unsigned long long nLength);
};
void sub_000000014005CDA0(String_140035890*, const char*, unsigned long long); // 0x000000014005CDA0
inline String_140035890::String_140035890(const String_140035890& other) { sub_000000014005CDA0(this, other.pData, other.nSize); }
inline String_140035890::String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }

template<class T> struct Optional_140C2E980
{
    union { T value; };
    bool engaged;
    Optional_140C2E980(const Optional_140C2E980& other) : engaged(other.engaged) { if (engaged) new(&value) T(other.value); }
};

struct Text_140C2E980 { const char* pText; unsigned long long nLength; };

struct Limits_140C2E980
{
    Optional_140C2E980<unsigned long long> id;          // 0x00
    Optional_140C2E980<String_140035890> name;          // 0x10
};

struct Object_140C2E980
{
    int nKind;                                          // 0x00
    void* pOwner;                                       // 0x08 (not set here)
    String_140035890 text;                              // 0x10
    Limits_140C2E980 first;                             // 0x38
    Limits_140C2E980 second;                            // 0x78
    String_140035890 label;                             // 0xB8
    void* pExtra;                                       // 0xE0
    bool bFlag;                                         // 0xE8
    bool bOther;                                        // 0xE9

    Object_140C2E980(void* pUnused, const Text_140C2E980& tLabel, bool bFlag, bool bOther,
                     const Limits_140C2E980& tFirst, const Limits_140C2E980& tSecond);
};

// Inferred: a kind-14 record built from its label, two optional limit pairs and two flags.
// 0x0000000140C2E980
Object_140C2E980::Object_140C2E980(void* pUnused, const Text_140C2E980& tLabel, bool bFlag, bool bOther,
                                   const Limits_140C2E980& tFirst, const Limits_140C2E980& tSecond)
    : nKind(14), first(tFirst), second(tSecond), label(tLabel.pText, tLabel.nLength), pExtra(0), bFlag(bFlag), bOther(bOther)
{
}
