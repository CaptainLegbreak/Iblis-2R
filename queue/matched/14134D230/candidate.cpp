struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Object_14134D230
{
    char _pad00[0x88];
    CRITICAL_SECTION tLock;         // 0x88
    char _padB0[0xE1 - 0xB0];
    bool bFlag;                     // 0xE1
};

// 0x000000014134D230
bool sub_000000014134D230(Object_14134D230* pObject)
{
    EnterCriticalSection(&pObject->tLock);
    const bool bFlag = pObject->bFlag;
    LeaveCriticalSection(&pObject->tLock);
    return bFlag;
}
