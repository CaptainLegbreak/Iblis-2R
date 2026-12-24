extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

struct String_140BE6690
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    bool Equals(const String_140BE6690& tOther) const
    {
        const unsigned long long nRight = tOther.nSize;
        const unsigned long long nLeft = nSize;
        unsigned long long n = nRight >= nLeft ? nLeft : nRight;
        if (n && memcmp(pData, tOther.pData, n))
            return false;
        return (int)nLeft - (int)nRight == 0;
    }
};
extern String_140BE6690 g_0000000141D68730;   // 0x0000000141D68730
extern String_140BE6690* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Variant_140BE6690
{
    char pad00[0x18];
    String_140BE6690* pString;              // 0x18
    int nCase;                              // 0x20

    const String_140BE6690& string_value() const { return nCase == 4 ? *pString : *g_0000000141CFBD30; }
};

struct Attribute_140BE6690
{
    char pad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char pad14[4];
    String_140BE6690* pName;                // 0x18
    Variant_140BE6690* pValue;              // 0x20

    static Attribute_140BE6690* default_instance_;
    const Variant_140BE6690& value() const { return pValue ? *pValue : *default_instance_->pValue; }
};
Attribute_140BE6690* Attribute_140BE6690::default_instance_;   // 0x0000000141D20960

struct RepeatedPtr_140BE6690
{
    Attribute_140BE6690** pElements;        // 0x00
    int nSize;                              // 0x08
};

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct Result_140BE6690
{
    char pad00[8];
    char tText[0x28];                       // 0x08
};

inline bool FindAttributeText_140BE6690(Attribute_140BE6690** pp, Attribute_140BE6690** ppEnd, Result_140BE6690* pResult)
{
    do
    {
        const Attribute_140BE6690* pAttribute = *pp;
        if ((pAttribute->nHasBits & 3) == 3 && pAttribute->value().nCase == 4 && pAttribute->pName->Equals(g_0000000141D68730))
        {
            const String_140BE6690& tText = pAttribute->value().string_value();
            sub_00000001400648B0(pResult->tText, tText.pData, tText.nSize);
            return true;
        }
    } while (++pp != ppEnd);
    return false;
}

// Finds the attribute with the shared name that holds a string and copies that string out.
// 0x0000000140BE6690
bool sub_0000000140BE6690(const RepeatedPtr_140BE6690* pAttributes, void* pUnused, Result_140BE6690* pResult)
{
    Attribute_140BE6690** pp = pAttributes->pElements;
    Attribute_140BE6690** ppEnd = pp + pAttributes->nSize;
    if (pp != ppEnd)
        return FindAttributeText_140BE6690(pp, ppEnd, pResult);
    return false;
}
