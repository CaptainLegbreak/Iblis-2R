// Resets every console variable whose value differs from its default: logs "Reset %s from %s to %s", copies the
// default over the value, re-parses it as a float and an int, and notifies; then logs how many of all were reset.
#include <algorithm>
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
extern "C" int __cdecl atoi(const char* szText);   // 0x00000001415762C0
extern "C" double __cdecl atof(const char* szText);   // 0x0000000141584370
// iblis: differs the CRT atof: the verified tree has only a placeholder void(void*) for it

struct String_1407CDD90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char pad10[0x18];
};

inline int Compare_1407CDD90(const String_1407CDD90& tLeft, const String_1407CDD90& tRight)
{
    unsigned long long nCount = tRight.nSize < tLeft.nSize ? tRight.nSize : tLeft.nSize;
    int nResult = nCount ? memcmp(tLeft.pData, tRight.pData, nCount) : 0;
    return nResult ? nResult : (int)tLeft.nSize - (int)tRight.nSize;
}
inline bool Equal_1407CDD90(const String_1407CDD90& tLeft, const String_1407CDD90& tRight)
{
    return Compare_1407CDD90(tLeft, tRight) == 0;
}

struct CVar_1407CDD90
{
    const char* szName;                     // 0x00
    char pad08[0x20];
    String_1407CDD90 sDefault;              // 0x28
    char pad50[0x38];
    String_1407CDD90 sValue;                // 0x88
    float fValue;                           // 0xB0
    int nValue;                             // 0xB4
};

struct Buffer_1400863A0
{
    CVar_1407CDD90** pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
};
Buffer_1400863A0* sub_00000001407CDA10();   // 0x00000001407CDA10
void sub_00000001400B07D0(const char* szFormat, ...);   // 0x00000001400B07D0
void sub_0000000140069E00(void* pString, const char* szText, unsigned long long nLength);   // 0x0000000140069E00
void sub_00000001407CDAA0(CVar_1407CDD90* pCVar);   // 0x00000001407CDAA0
// iblis: differs the same console variable, declared here with the fields this reset uses (CVar_1407CF1B0 elsewhere)
extern const char g_0000000141755338[];   // 0x0000000141755338

// 0x00000001407CDD90
void sub_00000001407CDD90()
{
    int nReset = 0;
    Buffer_1400863A0* pList = sub_00000001407CDA10();
    CVar_1407CDD90** ppEnd = pList->pData + pList->nCount;
    for (CVar_1407CDD90** ppCVar = pList->pData; ppCVar != ppEnd; ++ppCVar)
    {
        CVar_1407CDD90* pCVar = *ppCVar;
        if (Equal_1407CDD90(pCVar->sValue, pCVar->sDefault))
            continue;
        sub_00000001400B07D0("Reset %s from %s to %s", pCVar->szName, pCVar->sValue.pData, pCVar->sDefault.pData);
        sub_0000000140069E00(&(*ppCVar)->sValue, (*ppCVar)->sDefault.pData, (*ppCVar)->sDefault.nSize);
        CVar_1407CDD90* pReset = *ppCVar;
        pReset->fValue = (float)atof(pReset->sValue.pData);
        pReset->nValue = atoi(pReset->sValue.pData);
        sub_00000001407CDAA0(*ppCVar);
        ++nReset;
    }
    sub_00000001400B07D0(g_0000000141755338, nReset, (int)sub_00000001407CDA10()->nCount);
}
