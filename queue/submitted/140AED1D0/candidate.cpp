// Counts the table entries whose flags cover the requested mask (0x7FFFFFFF counts every entry).
struct Entry_0000000140AED1D0
{
    const char* szName;
    unsigned int nFlags;
};

struct Request_0000000140AED1D0
{
    void* pUnk0x00;
    const unsigned int* pMask;
};

extern const Entry_0000000140AED1D0 g_000000014168C130[];   // 0x000000014168C130

// 0x0000000140AED1D0
int sub_0000000140AED1D0(const Request_0000000140AED1D0* pRequest)
{
    unsigned int nMask = *pRequest->pMask;
    int nCount = 0;
    for (int i = 0; g_000000014168C130[i].szName; ++i)
    {
        if (nMask == 0x7FFFFFFF || (g_000000014168C130[i].nFlags & nMask) == nMask)
        {
            ++nCount;
        }
    }
    return nCount;
}
