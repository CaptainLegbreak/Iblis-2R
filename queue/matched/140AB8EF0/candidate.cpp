struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Locked_140AB8EF0
{
    char unk0x00[0x20];
    CRITICAL_SECTION* pLock;                // 0x20
};

void* sub_0000000140AB8F30(Locked_140AB8EF0* pObject, void* pKey);   // 0x0000000140AB8F30

// 0x0000000140AB8EF0
void* sub_0000000140AB8EF0(Locked_140AB8EF0* pObject, void* pKey)
{
    EnterCriticalSection(pObject->pLock);
    void* pResult = sub_0000000140AB8F30(pObject, pKey);
    LeaveCriticalSection(pObject->pLock);
    return pResult;
}
