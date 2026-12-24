long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140B4BD10
int sub_000000014005FAE0(char* szOut, unsigned long long nCapacity, const char* szFormat, ...);   // 0x000000014005FAE0
// iblis: differs this unit's own types for the same values

struct Key_140AE6500
{
    unsigned long long nValue;
};
typedef long long (*PathHook_140AE6500)(void* pContext, char* szPath, unsigned long long nSize, unsigned long long nArg6, unsigned long long nArg7, int nArg5);
struct Hook_140AE6500
{
    PathHook_140AE6500 pfnPath;             // 0x00
    void* pContext;                         // 0x08

    explicit operator bool() const { return pfnPath != nullptr; }
    long long Call(char* szPath, unsigned long long nSize, unsigned long long nArg6, unsigned long long nArg7, int nArg5) const { return pfnPath(pContext, szPath, nSize, nArg6, nArg7, nArg5); }
};
struct Storage_140AE6500
{
    char pad_0000[0x58];
    const char* szDirectory;                // 0x58
    Hook_140AE6500 tHook;                   // 0x60

    long long sub_0000000140AE6500(char* szPath, void* pUnused, Key_140AE6500 tKey, int nArg5, unsigned long long nArg6, unsigned long long nArg7);   // 0x0000000140AE6500
};

// The path of a data file: a hook of the owner may give it, else it is the key as hex text in the storage's folder.
// 0x0000000140AE6500
long long Storage_140AE6500::sub_0000000140AE6500(char* szPath, void* pUnused, Key_140AE6500 tKey, int nArg5, unsigned long long nArg6, unsigned long long nArg7)
{
    const Hook_140AE6500& tHook = this->tHook;
    if (tHook)
    {
        const long long nResult = tHook.Call(szPath, 0x30C, nArg6, nArg7, nArg5);
        if (nResult != 0)
            return nResult;
    }
    char szName[17] = {};
    sub_0000000140B4BD10(szName, 17, (const unsigned char*)&tKey, 8);
    if (szDirectory != nullptr)
        return sub_000000014005FAE0(szPath, 0x30C, "%s/%s.data", szDirectory, szName);
    return sub_000000014005FAE0(szPath, 0x30C, "%s.data", szName);
}
