// iblis: std:c++17
#include <string.h>
__forceinline char ToLower(int c)
{
    return c >= 'A' && c - 'A' <= 'Z' - 'A' ? static_cast<char>(c + 32) : static_cast<char>(c);
}
// 0x0000000140BC5FB0
static __declspec(noinline) int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond)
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

struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern const char g_00000001417D3290[];   // 0x00000001417D3290
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

// A typed value: the number or the text it holds, and which.
struct Value_140C5DB00
{
    char aUnknown00[0x18];
    union
    {
        long long nInt;                     // 0x18
        ProtoString_1413B9650* pText;       // 0x18
    };
    int nCase;                              // 0x20

    bool HasInt() const { return nCase == 2; }
    bool HasText() const { return nCase == 4; }
    long long GetInt() const { return HasInt() ? nInt : 0; }
    const ProtoString_1413B9650& GetText() const { return HasText() ? *pText : *g_0000000141DEAF58; }
};
// A name and its value.
struct Attribute_140C5DB00
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    Value_140C5DB00* pValue;                // 0x20

    static Attribute_140C5DB00* default_instance_;   // 0x0000000141E0FB88

    Attribute_140C5DB00(const Attribute_140C5DB00& tFrom) : pVtbl(g_00000001417D3290), pMetadata(nullptr)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Attribute_140C5DB00();   // 0x00000001411C7CC0
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pName = g_0000000141DEAF58;
        pValue = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    void MergeFrom(const Attribute_140C5DB00& tFrom);   // 0x00000001411C8380

    bool HasNameAndValue() const { return (aHasBits[0] & 3) == 3; }
    const Value_140C5DB00& GetValue() const { return pValue ? *pValue : *default_instance_->pValue; }
};
struct Iterator_140C5DB00
{
    Attribute_140C5DB00** pp;
    __forceinline bool operator!=(const Iterator_140C5DB00& t) const { return pp != t.pp; }
    __forceinline Iterator_140C5DB00& operator++() { ++pp; return *this; }
    __forceinline const Attribute_140C5DB00& operator*() const { return **pp; }
};
struct Attributes_140C5DB00
{
    __forceinline Iterator_140C5DB00 begin() const { return Iterator_140C5DB00{ ppElements }; }
    __forceinline Iterator_140C5DB00 end() const { return Iterator_140C5DB00{ ppElements + nCount }; }
    Attribute_140C5DB00** ppElements;       // 0x00
    int nCount;                             // 0x08
};

// Looks a text up by its name, whatever the case; false when no attribute has that name and kind.
__forceinline bool Find(const Attributes_140C5DB00& tAttributes, const char* szName, void* pResult)
{
    for (const Attribute_140C5DB00 tAttribute : tAttributes)
    {
        if (tAttribute.HasNameAndValue() && tAttribute.GetValue().HasText() && sub_0000000140BC5FB0(tAttribute.pName->pData, szName) == 0)
        {
            const ProtoString_1413B9650& tText = tAttribute.GetValue().GetText();
            sub_0000000140069E00(pResult, tText.pData, tText.nSize);
            return true;
        }
    }
    return false;
}
// 0x0000000140C5DB00
bool sub_0000000140C5DB00(const Attributes_140C5DB00& tAttributes, const char* szName, void* pResult)
{
    return tAttributes.begin() != tAttributes.end() ? Find(tAttributes, szName, pResult) : false;
}
