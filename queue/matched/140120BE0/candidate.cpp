#include "D2Assert.h"
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
struct Array_1400E8220
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390
struct Guard_140120BE0
{
    void* p;
    Guard_140120BE0(void* pLock) : p(pLock) { AcquireSRWLockShared(reinterpret_cast<_RTL_SRWLOCK*>(p)); }
    ~Guard_140120BE0() { ReleaseSRWLockShared(reinterpret_cast<_RTL_SRWLOCK*>(p)); }
};
struct Buffer_14075C6F0
{
    void* pLock;                            // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10

    unsigned int Read(void* pDest, unsigned int nLength)
    {
        AcquireSRWLockShared(reinterpret_cast<_RTL_SRWLOCK*>(this));
        if (nSize)
        {
            const unsigned int nRead = static_cast<unsigned int>(nLength > nSize ? nSize : nLength);
            memcpy(pDest, pData, nRead);
            ReleaseSRWLockShared(reinterpret_cast<_RTL_SRWLOCK*>(this));
            return nRead;
        }
        ReleaseSRWLockShared(reinterpret_cast<_RTL_SRWLOCK*>(this));
        return 0;
    }
};
struct Target_140080350;
Buffer_14075C6F0* sub_0000000140758CE0(Target_140080350* pContents, const char* szName, bool bQuiet);   // 0x0000000140758CE0
void sub_0000000140B4CC80(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140B4CC80
void sub_0000000140120530(unsigned char const* pData, unsigned long long nSize);   // 0x0000000140120530
struct sub_000000014002CD60_Element { char szName[0x3F]; };
extern sub_000000014002CD60_Element g_0000000141D22240[8];   // 0x0000000141D22240
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct Holder_140120BE0
{
    Array_1400E8220* pArray;                // 0x00
};
static __forceinline const char* FindExtension(const char* szPath)
{
    const char* pDot = nullptr;
    bool bStart = true;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
        {
            pDot = nullptr;
            bStart = true;
        }
        else if (*szPath == '.' && !bStart)
            pDot = szPath;
        else
            bStart = false;
    }
    return pDot ? pDot : szPath;
}

// Reads the player's save file and hands its bytes on.
// 0x0000000140120BE0
void sub_0000000140120BE0(Holder_140120BE0* pHolder, Target_140080350* pContents)
{
    const char* szName = g_0000000141D22240[static_cast<unsigned int>(g_PlayerIndex)].szName;
    char szPath[0x30C];
    sub_0000000140B4CC80(szPath, sizeof(szPath), szName, FindExtension(szName) - szName, ".d2s");
    Buffer_14075C6F0* pBuffer = sub_0000000140758CE0(pContents, szPath, false);
    sub_0000000140121390(pHolder->pArray, pBuffer->nSize);
    const unsigned int nRead = pBuffer->Read(pHolder->pArray->pData, static_cast<unsigned int>(pHolder->pArray->nCount));
    D2_ASSERT(nRead == pHolder->pArray->nCount);
    sub_0000000140120530(reinterpret_cast<const unsigned char*>(pHolder->pArray->pData), pHolder->pArray->nCount);
    pHolder->pArray->nCount = 0;
}
