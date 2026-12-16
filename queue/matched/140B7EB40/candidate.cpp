struct FileStream_140B7EB40
{
    unsigned char pad00[0x20];
    const char* szPath;   // 0x20
    unsigned char pad28[0x20];
    void* pFile;          // 0x48
};

void* sub_0000000141582480(const char* szPath, const char* szMode);   // 0x0000000141582480
int sub_0000000141582BF4(void* pFile, long nOffset, int nOrigin);     // 0x0000000141582BF4

// 0x0000000140B7EB40
int sub_0000000140B7EB40(FileStream_140B7EB40* pThis, long long nOffset, int nOrigin)
{
    if (nOrigin == 0 && nOffset == 0 && pThis->pFile == nullptr)
    {
        return 0;
    }
    void* pFile = pThis->pFile;
    if (!pFile)
    {
        pFile = sub_0000000141582480(pThis->szPath, "rb");
        pThis->pFile = pFile;
        if (!pFile)
        {
            return 1;
        }
    }
    return sub_0000000141582BF4(pFile, (long)nOffset, nOrigin) != 0 ? 2 : 0;
}
