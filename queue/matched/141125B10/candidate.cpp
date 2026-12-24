// iblis: std:c++17
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

extern void* g_00000001417CE390[];   // 0x00000001417CE390
extern const char g_00000001417E29A8[];   // 0x00000001417E29A8
extern const char g_00000001417BFE80[];   // 0x00000001417BFE80

struct Message_000000014119D330
{
    const void* pVtable;                    // 0x00
    void* internal_metadata;                // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* f_18;                             // 0x18
    int f_20;                               // 0x20
    int f_24;                               // 0x24

    __forceinline Message_000000014119D330(const Message_000000014119D330& from) : pVtable((const char*)g_00000001417CE390), internal_metadata(nullptr)
    {
        nCachedSize = 0; f_18 = nullptr; f_20 = 0; f_24 = 0; has_bits[0] = 0;
        MergeFrom(from);
    }
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct OwnedString_141125B10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set while the text is inline
    char aInline[0x10];                     // 0x18

    OwnedString_141125B10() { nSize = 0; pData = aInline; nCapacity = 0x800000000000000F; pData[0] = 0; }
    OwnedString_141125B10(const char* szText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, szText, nLength); }
};

struct Array_141125B10
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_141125B10() : pData(nullptr), nSize(0), nCapacity(0) {}
};

// A protobuf repeated field of pointers.
struct Repeated_141125B10
{
    void* pArena;                           // 0x00
    int nSize;                              // 0x08
    int nTotal;                             // 0x0C
    int nAllocated;                         // 0x10

    Repeated_141125B10() : pArena(nullptr), nSize(0), nTotal(0), nAllocated(0) {}
};

struct State_141125B10
{
    const void* pVtable;                    // 0x00
    void* internal_metadata;                // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    Repeated_141125B10 tRepeated;           // 0x18
    void* pRaw;                             // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int nUnk40;                             // 0x40
    int nUnk44;                             // 0x44
    ProtoString_1413B9650* pName;           // 0x48

    __forceinline State_141125B10() : pVtable(g_00000001417E29A8), internal_metadata(nullptr), pRaw(nullptr), n38(0), n3C(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(has_bits, 0, sizeof(has_bits));
        pName = pEmpty;
    }
};

struct Object_141125B10
{
    const void* pVtbl;                      // 0x000
    int nUnk008;                            // 0x008
    Message_000000014119D330 tMessage;      // 0x010
    OwnedString_141125B10 tFirst;           // 0x038
    OwnedString_141125B10 tSecond;          // 0x060
    OwnedString_141125B10 tThird;           // 0x088
    Array_141125B10 tEntries;               // 0x0B0
    Array_141125B10 tFirstList;             // 0x0C8
    Array_141125B10 tSecondList;            // 0x0E0
    Array_141125B10 tItems;                 // 0x0F8
    Repeated_141125B10 tFirstPointers;      // 0x110
    Repeated_141125B10 tSecondPointers;     // 0x128
    int nState;                             // 0x140
    State_141125B10 tState;                 // 0x148
    CRITICAL_SECTION tLock;                 // 0x198

    Object_141125B10(const Message_000000014119D330& tFrom);
};

// Constructs the object from the message it is for: everything else starts empty.
// 0x0000000141125B10
Object_141125B10::Object_141125B10(const Message_000000014119D330& tFrom)
    : pVtbl(g_00000001417BFE80), nUnk008(0), tMessage(tFrom), tFirst("", 0), tSecond("", 0), nState(1)
{
    InitializeCriticalSection(&tLock);
}
