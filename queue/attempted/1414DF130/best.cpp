struct CRITICAL_SECTION_1414DF130 { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1414DF130* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1414DF130* pSection);
struct Object_1414DF130 { char unk0x00[0x660]; CRITICAL_SECTION_1414DF130 tLock; };
bool sub_00000001414F3950(Object_1414DF130* pObject);   // 0x00000001414F3950
// 0x00000001414DF130
bool sub_00000001414DF130(Object_1414DF130* pObject)
{
    EnterCriticalSection(&pObject->tLock);
    bool bResult = !sub_00000001414F3950(pObject);
    LeaveCriticalSection(&pObject->tLock);
    return bResult;
}
