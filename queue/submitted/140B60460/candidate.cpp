long long sub_0000000140BC60B0(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140BC60B0
int sub_00000001400649E0(char* szOut, unsigned long long nCapacity, const char* szFormat, ...);   // 0x00000001400649E0
// iblis: differs this unit's own types for the same values

struct Key_140B60460
{
    unsigned long long nValue;
};
typedef long long (*PathHook_140B60460)(void* pContext, char* szPath, unsigned long long nSize, unsigned long long nArg6, unsigned long long nArg7, int nArg5);
struct Hook_140B60460
{
    PathHook_140B60460 pfnPath;             // 0x00
    void* pContext;                         // 0x08

    explicit operator bool() const { return pfnPath != nullptr; }
    long long Call(char* szPath, unsigned long long nSize, unsigned long long nArg6, unsigned long long nArg7, int nArg5) const { return pfnPath(pContext, szPath, nSize, nArg6, nArg7, nArg5); }
};
struct Storage_140B60460
{
    char pad_0000[0x58];
    const char* szDirectory;                // 0x58
    Hook_140B60460 tHook;                   // 0x60

    long long sub_0000000140B60460(char* szPath, void* pUnused, Key_140B60460 tKey, int nArg5, unsigned long long nArg6, unsigned long long nArg7);   // 0x0000000140B60460
};

// The path of a data file: a hook of the owner may give it, else it is the key as hex text in the storage's folder.
// 0x0000000140B60460
long long Storage_140B60460::sub_0000000140B60460(char* szPath, void* pUnused, Key_140B60460 tKey, int nArg5, unsigned long long nArg6, unsigned long long nArg7)
{
    const Hook_140B60460& tHook = this->tHook;
    if (tHook)
    {
        const long long nResult = tHook.Call(szPath, 0x30C, nArg6, nArg7, nArg5);
        if (nResult != 0)
            return nResult;
    }
    char szName[17] = {};
    sub_0000000140BC60B0(szName, 17, (const unsigned char*)&tKey, 8);
    if (szDirectory != nullptr)
        return sub_00000001400649E0(szPath, 0x30C, "%s/%s.data", szDirectory, szName);
    return sub_00000001400649E0(szPath, 0x30C, "%s.data", szName);
}
