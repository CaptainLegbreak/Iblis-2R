// iblis: std:c++17
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern const char g_00000001416F5450[];   // 0x00000001416F5450
extern const char g_00000001416D28A0[];   // 0x00000001416D28A0

struct Message_0000000141118C70
{
    const void* pVtable;                    // 0x00
    void* internal_metadata;                // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* f_18;                             // 0x18
    int f_20;                               // 0x20
    int f_24;                               // 0x24

    __forceinline Message_0000000141118C70(const Message_0000000141118C70& from) : pVtable((const char*)g_00000001416E0F88), internal_metadata(nullptr)
    {
        nCachedSize = 0; f_18 = nullptr; f_20 = 0; f_24 = 0; has_bits[0] = 0;
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct OwnedString_1410A13E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set while the text is inline
    char aInline[0x10];                     // 0x18

    OwnedString_1410A13E0() { nSize = 0; pData = aInline; nCapacity = 0x800000000000000F; pData[0] = 0; }
    OwnedString_1410A13E0(const char* szText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, szText, nLength); }
};

struct Array_1410A13E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_1410A13E0() : pData(nullptr), nSize(0), nCapacity(0) {}
};

// A protobuf repeated field of pointers.
struct Repeated_1410A13E0
{
    void* pArena;                           // 0x00
    int nSize;                              // 0x08
    int nTotal;                             // 0x0C
    int nAllocated;                         // 0x10

    Repeated_1410A13E0() : pArena(nullptr), nSize(0), nTotal(0), nAllocated(0) {}
};

struct State_1410A13E0
{
    const void* pVtable;                    // 0x00
    void* internal_metadata;                // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    Repeated_1410A13E0 tRepeated;           // 0x18
    void* pRaw;                             // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int nUnk40;                             // 0x40
    int nUnk44;                             // 0x44
    ProtoString_14132B2C0* pName;           // 0x48

    __forceinline State_1410A13E0() : pVtable(g_00000001416F5450), internal_metadata(nullptr), pRaw(nullptr), n38(0), n3C(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(has_bits, 0, sizeof(has_bits));
        pName = pEmpty;
    }
};

struct Object_1410A13E0
{
    const void* pVtbl;                      // 0x000
    int nUnk008;                            // 0x008
    Message_0000000141118C70 tMessage;      // 0x010
    OwnedString_1410A13E0 tFirst;           // 0x038
    OwnedString_1410A13E0 tSecond;          // 0x060
    OwnedString_1410A13E0 tThird;           // 0x088
    Array_1410A13E0 tEntries;               // 0x0B0
    Array_1410A13E0 tFirstList;             // 0x0C8
    Array_1410A13E0 tSecondList;            // 0x0E0
    Array_1410A13E0 tItems;                 // 0x0F8
    Repeated_1410A13E0 tFirstPointers;      // 0x110
    Repeated_1410A13E0 tSecondPointers;     // 0x128
    int nState;                             // 0x140
    State_1410A13E0 tState;                 // 0x148
    CRITICAL_SECTION tLock;                 // 0x198

    Object_1410A13E0(const Message_0000000141118C70& tFrom);
};

// Constructs the object from the message it is for: everything else starts empty.
// 0x00000001410A13E0
Object_1410A13E0::Object_1410A13E0(const Message_0000000141118C70& tFrom)
    : pVtbl(g_00000001416D28A0), nUnk008(0), tMessage(tFrom), tFirst("", 0), tSecond("", 0), nState(1)
{
    InitializeCriticalSection(&tLock);
}
