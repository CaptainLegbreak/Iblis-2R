// Resets every console variable whose value differs from its default: logs "Reset %s from %s to %s", copies the
// default over the value, re-parses it as a float and an int, and notifies; then logs how many of all were reset.
#include <algorithm>
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
extern "C" int __cdecl atoi(const char* szText);   // 0x00000001414E7C80
extern "C" double __cdecl atof(const char* szText);   // 0x00000001414F5C50
// iblis: differs the CRT atof: the verified tree has only a placeholder void(void*) for it

struct String_14075CE50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char pad10[0x18];
};

inline int Compare_14075CE50(const String_14075CE50& tLeft, const String_14075CE50& tRight)
{
    unsigned long long nCount = tRight.nSize < tLeft.nSize ? tRight.nSize : tLeft.nSize;
    int nResult = nCount ? memcmp(tLeft.pData, tRight.pData, nCount) : 0;
    return nResult ? nResult : (int)tLeft.nSize - (int)tRight.nSize;
}
inline bool Equal_14075CE50(const String_14075CE50& tLeft, const String_14075CE50& tRight)
{
    return Compare_14075CE50(tLeft, tRight) == 0;
}

struct CVar_14075CE50
{
    const char* szName;                     // 0x00
    char pad08[0x20];
    String_14075CE50 sDefault;              // 0x28
    char pad50[0x38];
    String_14075CE50 sValue;                // 0x88
    float fValue;                           // 0xB0
    int nValue;                             // 0xB4
};

struct Buffer_140077640
{
    CVar_14075CE50** pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
};
Buffer_140077640* sub_000000014075CAD0();   // 0x000000014075CAD0
void sub_000000014009F9C0(const char* szFormat, ...);   // 0x000000014009F9C0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014075CB60(CVar_14075CE50* pCVar);   // 0x000000014075CB60
// iblis: differs the same console variable, declared here with the fields this reset uses (CVar_14075E270 elsewhere)

// 0x000000014075CE50
void sub_000000014075CE50()
{
    int nReset = 0;
    Buffer_140077640* pList = sub_000000014075CAD0();
    CVar_14075CE50** ppEnd = pList->pData + pList->nCount;
    for (CVar_14075CE50** ppCVar = pList->pData; ppCVar != ppEnd; ++ppCVar)
    {
        CVar_14075CE50* pCVar = *ppCVar;
        if (Equal_14075CE50(pCVar->sValue, pCVar->sDefault))
            continue;
        sub_000000014009F9C0("Reset %s from %s to %s", pCVar->szName, pCVar->sValue.pData, pCVar->sDefault.pData);
        ((String_1400357E0*)(&(*ppCVar)->sValue))->assign((*ppCVar)->sDefault.pData, (*ppCVar)->sDefault.nSize);
        CVar_14075CE50* pReset = *ppCVar;
        pReset->fValue = (float)atof(pReset->sValue.pData);
        pReset->nValue = atoi(pReset->sValue.pData);
        sub_000000014075CB60(*ppCVar);
        ++nReset;
    }
    sub_000000014009F9C0("Reset (%d/%d) CVars to their default values\n", nReset, (int)sub_000000014075CAD0()->nCount);
}
