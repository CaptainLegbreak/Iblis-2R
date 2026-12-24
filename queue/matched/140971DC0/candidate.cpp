// 0x0000000140971DC0  returns the index of the entry whose name equals pszName (0 when none matches)


#include <cstring>

struct Table_140971DC0
{
    char unk0x00[0x10];
    int nCount;                             // 0x10
};

int sub_000000014097B9F0(Table_140971DC0* pTable, unsigned int nIndex, const char** ppszName);   // 0x000000014097B9F0
// iblis: differs the second argument is the entry index and the third receives the entry's name; it returns nonzero on failure

// 0x0000000140971DC0
unsigned int sub_0000000140971DC0(Table_140971DC0* pTable, const char* pszName)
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
        if (!sub_000000014097B9F0(pTable, i, &pszEntry) && !strcmp(pszName, pszEntry))
            return i;
    } while (++i < nLimit);
    return 0;
}
