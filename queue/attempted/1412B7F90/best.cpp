extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern void* volatile g_0000000141DCE268;   // 0x0000000141DCE268

struct Element_1412B8D30
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char a18[0x10];
};

struct Vector_1412B8D30
{
    Element_1412B8D30* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};
Element_1412B8D30* sub_00000001412B8D30(Vector_1412B8D30* pThis, Element_1412B8D30* pWhere);   // 0x00000001412B8D30

struct Text_1412B7F90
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
struct Scene_1412B7F90
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bActive;                           // 0x179
};

inline void CheckThread_1412B7F90(Scene_1412B7F90* pScene)
{
    if (pScene && ((pScene->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
}

struct Owner_1412B7F90
{
    char pad00[0xE8];
    Scene_1412B7F90* pSecond;               // 0xE8
    char padF0[8];
    Scene_1412B7F90* pFirst;                // 0xF8
    char pad100[0x268 - 0x100];
    Vector_1412B8D30 tNames;                // 0x268

    void sub_00000001412B7F90(const Text_1412B7F90* pName);
};

// Removes a name from the list while both scenes are active.
// 0x00000001412B7F90
void Owner_1412B7F90::sub_00000001412B7F90(const Text_1412B7F90* pName)
{
    CheckThread_1412B7F90(pFirst);
    if (!pFirst->bActive)
        return;
    CheckThread_1412B7F90(pSecond);
    if (!pSecond->bActive)
        return;
    Element_1412B8D30* pIt = tNames.pData;
    Element_1412B8D30* pEnd = tNames.pData + tNames.nSize;
    for (; pIt != pEnd; ++pIt)
    {
        if (CompareText(pIt->pData, pIt->nSize, pName->pData, pName->nSize) == 0)
            break;
    }
    if (pIt != tNames.pData + tNames.nSize)
        sub_00000001412B8D30(&tNames, pIt);
}
