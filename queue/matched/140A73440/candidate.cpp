// Counts the table entries whose flags cover the requested mask (0x7FFFFFFF counts every entry).
struct Entry_0000000140A73440
{
    const char* szName;
    unsigned int nFlags;
};

struct Request_0000000140A73440
{
    void* pUnk0x00;
    const unsigned int* pMask;
};

extern const Entry_0000000140A73440 g_00000001415A6200[];   // 0x00000001415A6200

// 0x0000000140A73440
int sub_0000000140A73440(const Request_0000000140A73440* pRequest)
{
    unsigned int nMask = *pRequest->pMask;
    int nCount = 0;
    for (int i = 0; g_00000001415A6200[i].szName; ++i)
    {
        if (nMask == 0x7FFFFFFF || (g_00000001415A6200[i].nFlags & nMask) == nMask)
        {
            ++nCount;
        }
    }
    return nCount;
}
