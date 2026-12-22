int sub_00000001400649E0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400649E0
void sub_0000000140BC60B0(void* a0, void* a1, void* a2, int a3);   // 0x0000000140BC60B0

struct Key_140B60460 { unsigned long long nValue; };
typedef long long (*PathHook_140B60460)(void* pContext, char* pBuffer, unsigned long long nSize, void* pArg6, void* pArg7, int nArg5);
struct Storage_140B60460
{
    char unk0x00[0x58];
    const char* szDirectory;            // 0x58
    PathHook_140B60460 pfnPath;         // 0x60
    void* pPathContext;                 // 0x68
};

// 0x140B60460
long long sub_0000000140B60460(Storage_140B60460* pStorage, char* pBuffer, void* pUnused, Key_140B60460 tKey, int nArg5, void* pArg6, void* pArg7)
{
    if (pStorage->pfnPath) {
        long long nResult = pStorage->pfnPath(pStorage->pPathContext, pBuffer, 0x30C, pArg6, pArg7, nArg5);
        if (nResult)
            return nResult;
    }
    char aName[17] = {};
    sub_0000000140BC60B0(aName, reinterpret_cast<void*>(17), &tKey, 8);
    if (pStorage->szDirectory)
        return sub_00000001400649E0(pBuffer, reinterpret_cast<void*>(0x30C), "%s/%s.data", pStorage->szDirectory, aName);
    return sub_00000001400649E0(pBuffer, reinterpret_cast<void*>(0x30C), "%s.data", aName);
}
