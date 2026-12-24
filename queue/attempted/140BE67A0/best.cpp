#include <cstring>

struct String_140BE67A0
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

struct Field2_141128520
{
    char pad00[0x18];
    long long nIntValue;            // 0x18
    int nKind;                      // 0x20
};

struct Default_141128520
{
    char pad00[0x10];
    unsigned int nHasBits;          // 0x10
    String_140BE67A0* pName;        // 0x18
    Field2_141128520* pField2;      // 0x20
};

extern Default_141128520* g_0000000141D20960;   // 0x0000000141D20960
extern char g_0000000141D68730[];   // 0x0000000141D68730

struct Attributes_140BE67A0
{
    Default_141128520** pData;      // 0x00
    int nSize;                      // 0x08
};

struct Format_140BE67A0
{
    char pad00[0x10];
    unsigned int nHasBits;          // 0x10
    char pad14[4];
    int nValue;                     // 0x18
    int nCode;                      // 0x1C
    int nVersion;                   // 0x20
};

inline const Field2_141128520& ATTRIBUTE_GetValue(const Default_141128520* pAttribute, const Default_141128520* pDefault)
{
    return pAttribute->pField2 ? *pAttribute->pField2 : *pDefault->pField2;
}

inline int STRING_Compare(const String_140BE67A0& tLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nLength = nRight < tLeft.nSize ? nRight : tLeft.nSize;
    int nResult = nLength ? memcmp(tLeft.pData, pRight, nLength) : 0;
    if (!nResult)
        nResult = (int)(tLeft.nSize - nRight);
    return nResult;
}

inline bool FORMAT_ApplyAttribute(Default_141128520** pBegin, Default_141128520** pEnd, Format_140BE67A0* pFormat)
{
    const String_140BE67A0& tKey = *(const String_140BE67A0*)g_0000000141D68730;
    const char* pKey = tKey.pData;
    const Default_141128520* pDefault = g_0000000141D20960;
    const unsigned long long nKey = tKey.nSize;
    for (Default_141128520** p = pBegin; p != pEnd; ++p)
    {
        const Default_141128520* pAttribute = *p;
        if ((pAttribute->nHasBits & 3) == 3 && ATTRIBUTE_GetValue(pAttribute, pDefault).nKind == 6
            && !STRING_Compare(*pAttribute->pName, pKey, nKey))
        {
            pFormat->nHasBits |= 4;
            pFormat->nVersion = 100;
            pFormat->nHasBits |= 2;
            pFormat->nCode = 0x4F5349;
            const Field2_141128520& tValue = ATTRIBUTE_GetValue(pAttribute, pDefault);
            const long long nValue = tValue.nKind == 6 ? tValue.nIntValue : 0;
            pFormat->nHasBits |= 1;
            pFormat->nValue = (int)nValue;
            return true;
        }
    }
    return false;
}

// Looks for the attribute named by the global key with an integer value; when found, fills in the format (code
// 'ISO', version 100) with that value.
// 0x0000000140BE67A0
bool sub_0000000140BE67A0(const Attributes_140BE67A0* pAttributes, void* pUnused, Format_140BE67A0* pFormat)
{
    Default_141128520** pBegin = pAttributes->pData;
    Default_141128520** pEnd = pBegin + pAttributes->nSize;
    if (pBegin != pEnd)
        return FORMAT_ApplyAttribute(pBegin, pEnd, pFormat);
    return false;
}
