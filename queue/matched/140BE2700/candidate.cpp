// iblis: std:c++17
#include <string.h>
__forceinline char ToLower(int c)
{
    return c >= 'A' && c - 'A' <= 'Z' - 'A' ? static_cast<char>(c + 32) : static_cast<char>(c);
}
// 0x0000000140B4BC10
static __declspec(noinline) int sub_0000000140B4BC10(const char* szFirst, const char* szSecond)
{
    int nFirst;
    int nSecond;
    do
    {
        nFirst = static_cast<unsigned char>(ToLower(*szFirst));
        szFirst++;
        nSecond = static_cast<unsigned char>(ToLower(*szSecond));
        szSecond++;
    } while (nFirst && nFirst == nSecond);
    return nFirst - nSecond;
}

struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern const char g_00000001416E5CA0[];   // 0x00000001416E5CA0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

// A typed value: the number or the text it holds, and which.
struct Value_140BE2700
{
    char aUnknown00[0x18];
    union
    {
        long long nInt;                     // 0x18
        ProtoString_14132B2C0* pText;       // 0x18
    };
    int nCase;                              // 0x20

    bool HasInt() const { return nCase == 2; }
    bool HasText() const { return nCase == 4; }
    long long GetInt() const { return HasInt() ? nInt : 0; }
    const ProtoString_14132B2C0& GetText() const { return HasText() ? *pText : *g_0000000141CFBD30; }
};
// A name and its value.
struct Attribute_140BE2700
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_14132B2C0* pName;           // 0x18
    Value_140BE2700* pValue;                // 0x20

    static Attribute_140BE2700* default_instance_;   // 0x0000000141D20960

    Attribute_140BE2700(const Attribute_140BE2700& tFrom) : pVtbl(g_00000001416E5CA0), pMetadata(nullptr)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Attribute_140BE2700();   // 0x0000000141143560
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pName = g_0000000141CFBD30;
        pValue = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Attribute_140BE2700& tFrom);   // 0x0000000141143C20

    bool HasNameAndValue() const { return (aHasBits[0] & 3) == 3; }
    const Value_140BE2700& GetValue() const { return pValue ? *pValue : *default_instance_->pValue; }
};
struct Iterator_140BE2700
{
    Attribute_140BE2700** pp;
    __forceinline bool operator!=(const Iterator_140BE2700& t) const { return pp != t.pp; }
    __forceinline Iterator_140BE2700& operator++() { ++pp; return *this; }
    __forceinline const Attribute_140BE2700& operator*() const { return **pp; }
};
struct Attributes_140BE2700
{
    __forceinline Iterator_140BE2700 begin() const { return Iterator_140BE2700{ ppElements }; }
    __forceinline Iterator_140BE2700 end() const { return Iterator_140BE2700{ ppElements + nCount }; }
    Attribute_140BE2700** ppElements;       // 0x00
    int nCount;                             // 0x08
};

// Looks a text up by its name, whatever the case; false when no attribute has that name and kind.
__forceinline bool Find(const Attributes_140BE2700& tAttributes, const char* szName, void* pResult)
{
    for (const Attribute_140BE2700 tAttribute : tAttributes)
    {
        if (tAttribute.HasNameAndValue() && tAttribute.GetValue().HasText() && sub_0000000140B4BC10(tAttribute.pName->pData, szName) == 0)
        {
            const ProtoString_14132B2C0& tText = tAttribute.GetValue().GetText();
            sub_00000001400648B0(pResult, tText.pData, tText.nSize);
            return true;
        }
    }
    return false;
}
// 0x0000000140BE2700
bool sub_0000000140BE2700(const Attributes_140BE2700& tAttributes, const char* szName, void* pResult)
{
    return tAttributes.begin() != tAttributes.end() ? Find(tAttributes, szName, pResult) : false;
}
