extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

struct String_140C61AA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    bool Equals(const String_140C61AA0& tOther) const
    {
        const unsigned long long nRight = tOther.nSize;
        const unsigned long long nLeft = nSize;
        unsigned long long n = nRight >= nLeft ? nLeft : nRight;
        if (n && memcmp(pData, tOther.pData, n))
            return false;
        return (int)nLeft - (int)nRight == 0;
    }
};
extern String_140C61AA0 g_0000000141E57B00;   // 0x0000000141E57B00
extern String_140C61AA0* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Variant_140C61AA0
{
    char pad00[0x18];
    String_140C61AA0* pString;              // 0x18
    int nCase;                              // 0x20

    const String_140C61AA0& string_value() const { return nCase == 4 ? *pString : *g_0000000141DEAF58; }
};

struct Attribute_140C61AA0
{
    char pad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char pad14[4];
    String_140C61AA0* pName;                // 0x18
    Variant_140C61AA0* pValue;              // 0x20

    static Attribute_140C61AA0* default_instance_;
    const Variant_140C61AA0& value() const { return pValue ? *pValue : *default_instance_->pValue; }
};
Attribute_140C61AA0* Attribute_140C61AA0::default_instance_;   // 0x0000000141E0FB88

struct RepeatedPtr_140C61AA0
{
    Attribute_140C61AA0** pElements;        // 0x00
    int nSize;                              // 0x08
};

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Result_140C61AA0
{
    char pad00[8];
    char tText[0x28];                       // 0x08
};

inline bool FindAttributeText_140C61AA0(Attribute_140C61AA0** pp, Attribute_140C61AA0** ppEnd, Result_140C61AA0* pResult)
{
    do
    {
        const Attribute_140C61AA0* pAttribute = *pp;
        if ((pAttribute->nHasBits & 3) == 3 && pAttribute->value().nCase == 4 && pAttribute->pName->Equals(g_0000000141E57B00))
        {
            const String_140C61AA0& tText = pAttribute->value().string_value();
            sub_0000000140069E00(pResult->tText, tText.pData, tText.nSize);
            return true;
        }
    } while (++pp != ppEnd);
    return false;
}

// Finds the attribute with the shared name that holds a string and copies that string out.
// 0x0000000140C61AA0
bool sub_0000000140C61AA0(const RepeatedPtr_140C61AA0* pAttributes, void* pUnused, Result_140C61AA0* pResult)
{
    Attribute_140C61AA0** pp = pAttributes->pElements;
    Attribute_140C61AA0** ppEnd = pp + pAttributes->nSize;
    if (pp != ppEnd)
        return FindAttributeText_140C61AA0(pp, ppEnd, pResult);
    return false;
}
