// 0x00000001401592F0: loads the key bindings from a shared buffer: version 0x25 then up to 138 ten-byte bindings,
// the rest filled from the defaults (dropping a key already in use); every action 0..68 must be bound and no key
// may be bound twice. Copies the bindings out on success.
extern "C" void* __cdecl memset(void*, int, unsigned long long);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memset, memcpy)

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

#pragma pack(push, 1)
struct D2UnknownStrc
{
    int n0;                                 // 0x00
    unsigned short n4;                      // 0x04
    int n6;                                 // 0x06
};
#pragma pack(pop)
D2UnknownStrc* sub_0000000140155660(D2UnknownStrc* pThis);   // 0x0000000140155660

struct Binding_1401592F0
{
    int nAction;
    unsigned short nKey;
    int nModifiers;
};

#pragma pack(push, 1)
struct KeyConfig_1401592F0
{
    unsigned short nVersion;
    D2UnknownStrc aBindings[138];
};
#pragma pack(pop)
static_assert(sizeof(KeyConfig_1401592F0) == 0x566, "size");

struct SharedBuffer_1401592F0
{
    _RTL_SRWLOCK tLock;
    void* pData;
    unsigned long long nSize;
};

static __forceinline bool IsBound(const D2UnknownStrc* pBindings, unsigned int nAction)
{
    for (long long j = 0; j < 138; ++j)
        if (pBindings[j].n0 == nAction)
            return true;
    return false;
}

// 0x00000001401592F0
bool sub_00000001401592F0(SharedBuffer_1401592F0* pSource, D2UnknownStrc* pBindings, const D2UnknownStrc* pDefaults)
{
    if (!pSource || pSource->nSize <= 0)
        return false;
    KeyConfig_1401592F0 tConfig;
    memset(&tConfig, 0, sizeof(tConfig));
    for (int i = 0; i < 138; ++i)
        sub_0000000140155660(&tConfig.aBindings[i]);
    AcquireSRWLockShared(&pSource->tLock);
    unsigned long long nSize = pSource->nSize;
    if (nSize)
    {
        unsigned int nRead = nSize < sizeof(tConfig) ? (unsigned int)nSize : (unsigned int)sizeof(tConfig);
        memcpy(&tConfig, pSource->pData, nRead);
        ReleaseSRWLockShared(&pSource->tLock);

        unsigned int nBody = nRead - 2;
        unsigned int nCount = nBody / 10;
        unsigned int nRestLocal = nBody - nCount * 10;
    unsigned int& nRest = nRestLocal;
        if (nRead < 2 || nRest || nCount > 138 || tConfig.nVersion != 0x25)
            return false;

        for (long long i = (int)nCount; i < 138; ++i)
        {
            D2UnknownStrc* pBinding = &tConfig.aBindings[i];
            *pBinding = pDefaults[i];
            unsigned short nKey = pBinding->n4;
            if (nKey != 0xFFFF)
            {
                for (long long j = 0; j < i; ++j)
                {
                    if (nKey == tConfig.aBindings[j].n4)
                    {
                        pBinding->n4 = 0xFFFF;
                        break;
                    }
                }
            }
        }

        for (unsigned int nAction = 0; nAction < 69; ++nAction)
        {
            if (!IsBound(tConfig.aBindings, nAction))
                return false;
        }

        for (long long i = 0; i < 138; ++i)
        {

            if ((tConfig.aBindings[i].n4) == 0xFFFF)
                continue;
            for (long long j = i + 1; j < 138; ++j)
                if ((tConfig.aBindings[i].n4) == tConfig.aBindings[j].n4)
                    return false;
        }

        if (pBindings)
            { auto t_3556 = sizeof(tConfig.aBindings); memcpy(pBindings, tConfig.aBindings, t_3556); }
        return true;
    }
    ReleaseSRWLockShared(&pSource->tLock);
    return false;
}
