struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Object_00000001412C5D70 { char pad0[0x88]; CRITICAL_SECTION tLock; char padB0[0xE2 - 0xB0]; bool bFlag; };

// 0x00000001412C5D70
bool sub_00000001412C5D70(Object_00000001412C5D70* pObject)
{
    EnterCriticalSection(&pObject->tLock);
    bool bFlag = pObject->bFlag;
    LeaveCriticalSection(&pObject->tLock);
    return bFlag;
}
