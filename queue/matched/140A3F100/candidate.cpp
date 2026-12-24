struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Locked_140A3F100
{
    char unk0x00[0x20];
    CRITICAL_SECTION* pLock;                // 0x20
};

void* sub_0000000140A3F140(Locked_140A3F100* pObject, void* pKey);   // 0x0000000140A3F140

// 0x0000000140A3F100
void* sub_0000000140A3F100(Locked_140A3F100* pObject, void* pKey)
{
    EnterCriticalSection(pObject->pLock);
    void* pResult = sub_0000000140A3F140(pObject, pKey);
    LeaveCriticalSection(pObject->pLock);
    return pResult;
}
