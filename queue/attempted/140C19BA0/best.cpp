// std::remove_if over 0x30-byte keyed entries, removing those equal to pKey: types 3 to 5 match on type alone,
// others on type and name. Survivors are moved down (type copied, name move-assigned); returns the new end.
#include <string.h>

struct InlineString16_0000000140C19FA0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aInline[16];           // 0x18
};

void Payload_1402A5F60(InlineString16_0000000140C19FA0* pDest, InlineString16_0000000140C19FA0* pSource);   // 0x0000000140088E90

struct Key_140C19BA0
{
    int nType;                                  // 0x00
    InlineString16_0000000140C19FA0 tName;      // 0x08
};

static inline bool NamesEqual_140C19BA0(const InlineString16_0000000140C19FA0& tLeft, const InlineString16_0000000140C19FA0& tRight)
{
    unsigned long long nCount = tRight.nSize < tLeft.nSize ? tRight.nSize : tLeft.nSize;
    if (nCount && memcmp(tLeft.pData, tRight.pData, nCount) != 0)
        return false;
    return (int)tLeft.nSize == (int)tRight.nSize;
}

static inline bool KeysEqual_140C19BA0(const Key_140C19BA0& tLeft, const Key_140C19BA0& tRight)
{
    if ((unsigned int)(tLeft.nType - 3) <= 2)
        return tLeft.nType == tRight.nType;
    if (tLeft.nType != tRight.nType)
        return false;
    return NamesEqual_140C19BA0(tLeft.tName, tRight.tName);
}

// 0x0000000140C19BA0
Key_140C19BA0* sub_0000000140C19BA0(Key_140C19BA0* pFirst, Key_140C19BA0* pLast, const Key_140C19BA0* pKey)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (KeysEqual_140C19BA0(*pFirst, *pKey))
            break;
    }
    Key_140C19BA0* pNext = pFirst;
    if (pFirst != pLast)
    {
        for (; pFirst != pLast; ++pFirst)
        {
            if (!KeysEqual_140C19BA0(*pFirst, *pKey))
            {
                pNext->nType = pFirst->nType;
                Payload_1402A5F60(&pNext->tName, &pFirst->tName);
                ++pNext;
            }
        }
    }
    return pNext;
}
