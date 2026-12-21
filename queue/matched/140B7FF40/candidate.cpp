extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

// Finds the table entry whose name is a suffix of the given name and returns the value stored with it.
struct NameEntry_140B7FF40
{
    const char* pName;
    void* pValue;
};

extern NameEntry_140B7FF40 g_00000001416A8000[];   // 0x00000001416A8000
int sub_0000000140BA0270(const char* pName, const char* pOther);   // 0x0000000140BA0270

// 0x0000000140B7FF40
void* sub_0000000140B7FF40(const char* pName)
{
    if (!pName)
        return nullptr;
    unsigned long long nLength = strlen(pName);
    const char* pEnd = pName + nLength;
    for (unsigned int i = 0; i < 10; ++i)
    {
        const char* pSuffix = g_00000001416A8000[i].pName;
        unsigned long long nSuffix = strlen(pSuffix);
        if (nLength >= nSuffix && sub_0000000140BA0270(pEnd - nSuffix, pSuffix))
            return g_00000001416A8000[i].pValue;
    }
    return nullptr;
}
