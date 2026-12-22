extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern void* volatile g_0000000141EBD620;   // 0x0000000141EBD620

struct Element_14133F7F0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x10];
};

struct Vector_14133F7F0
{
    Element_14133F7F0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};
Element_14133F7F0* sub_000000014133F7F0(Vector_14133F7F0* pThis, Element_14133F7F0* pWhere);   // 0x000000014133F7F0

struct Text_14133EA50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft;
    if (nRight < nLeft)
        nCompare = nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

// A scene whose debug-thread check is on bit 4 of its flags.
struct Scene_14133EA50
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bActive;                           // 0x179
};

inline void CheckThread_14133EA50(Scene_14133EA50* pScene)
{
    if (pScene && ((pScene->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
}

struct Owner_14133EA50
{
    char pad00[0xE8];
    Scene_14133EA50* pSecond;               // 0xE8
    char padF0[8];
    Scene_14133EA50* pFirst;                // 0xF8
    char pad100[0x268 - 0x100];
    Vector_14133F7F0 tNames;                // 0x268

    void sub_000000014133EA50(const Text_14133EA50* pName);
};

// Removes a name from the list while both scenes are active.
// 0x000000014133EA50
void Owner_14133EA50::sub_000000014133EA50(const Text_14133EA50* pName)
{
    CheckThread_14133EA50(pFirst);
    if (!pFirst->bActive)
        return;
    CheckThread_14133EA50(pSecond);
    if (!pSecond->bActive)
        return;
    Element_14133F7F0* pIt = tNames.pData;
    Element_14133F7F0* pEnd = tNames.pData + tNames.nSize;
    for (; pIt != pEnd; ++pIt)
    {
        if (CompareText(pIt->pData, pIt->nSize, pName->pData, pName->nSize) == 0)
            break;
    }
    if (pIt != tNames.pData + tNames.nSize)
        sub_000000014133F7F0(&tNames, pIt);
}
