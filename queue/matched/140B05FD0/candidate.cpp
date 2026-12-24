extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

// Finds the table entry whose name is a suffix of the given name and returns the value stored with it.
struct NameEntry_140B05FD0
{
    const char* pName;
    void* pValue;
};

extern NameEntry_140B05FD0 g_00000001415C2090[];   // 0x00000001415C2090
int sub_0000000140B26300(const char* pName, const char* pOther);   // 0x0000000140B26300

// 0x0000000140B05FD0
void* sub_0000000140B05FD0(const char* pName)
{
    if (!pName)
        return nullptr;
    unsigned long long nLength = strlen(pName);
    const char* pEnd = pName + nLength;
    for (unsigned int i = 0; i < 10; ++i)
    {
        const char* pSuffix = g_00000001415C2090[i].pName;
        unsigned long long nSuffix = strlen(pSuffix);
        if (nLength >= nSuffix && sub_0000000140B26300(pEnd - nSuffix, pSuffix))
            return g_00000001415C2090[i].pValue;
    }
    return nullptr;
}
