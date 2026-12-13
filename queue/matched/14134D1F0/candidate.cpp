struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Object_000000014134D1F0 { char pad0[0x88]; CRITICAL_SECTION tLock; char padB0[0xE2 - 0xB0]; bool bFlag; };

// 0x000000014134D1F0
bool sub_000000014134D1F0(Object_000000014134D1F0* pObject)
{
    EnterCriticalSection(&pObject->tLock);
    bool bFlag = pObject->bFlag;
    LeaveCriticalSection(&pObject->tLock);
    return bFlag;
}
