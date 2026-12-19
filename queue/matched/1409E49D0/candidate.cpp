// 0x00000001409E49D0  returns the index of the entry whose name equals pszName (0 when none matches)

extern "C" int __cdecl strcmp(const char* pszA, const char* pszB);
#pragma intrinsic(strcmp)

struct Table_1409E49D0
{
    char unk0x00[0x10];
    int nCount;                             // 0x10
};

int sub_00000001409EE600(Table_1409E49D0* pTable, unsigned int nIndex, const char** ppszName);   // 0x00000001409EE600
// iblis: differs the second argument is the entry index and the third receives the entry's name; it returns nonzero on failure

// 0x00000001409E49D0
unsigned int sub_00000001409E49D0(Table_1409E49D0* pTable, const char* pszName)
{
    int nCount = pTable->nCount;
    unsigned int nLimit = 0xFFFFFFFF;
    if (nCount < 0)
        return 0;
    if ((unsigned int)nCount < nLimit)
    {
        nLimit = nCount;
        if (!nLimit)
            return 0;
    }
    unsigned int i = 0;
    do
    {
        const char* pszEntry;
        if (!sub_00000001409EE600(pTable, i, &pszEntry) && !strcmp(pszName, pszEntry))
            return i;
    } while (++i < nLimit);
    return 0;
}
