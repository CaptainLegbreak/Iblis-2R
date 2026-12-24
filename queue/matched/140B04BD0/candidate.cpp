struct FileStream_140B04BD0
{
    unsigned char pad00[0x20];
    const char* szPath;   // 0x20
    unsigned char pad28[0x20];
    void* pFile;          // 0x48
};

void* sub_00000001414F3D60(const char* szPath, const char* szMode);   // 0x00000001414F3D60
int sub_00000001414F44D4(void* pFile, long nOffset, int nOrigin);     // 0x00000001414F44D4

// 0x0000000140B04BD0
int sub_0000000140B04BD0(FileStream_140B04BD0* pThis, long long nOffset, int nOrigin)
{
    if (nOrigin == 0 && nOffset == 0 && pThis->pFile == nullptr)
    {
        return 0;
    }
    void* pFile = pThis->pFile;
    if (!pFile)
    {
        pFile = sub_00000001414F3D60(pThis->szPath, "rb");
        pThis->pFile = pFile;
        if (!pFile)
        {
            return 1;
        }
    }
    return sub_00000001414F44D4(pFile, (long)nOffset, nOrigin) != 0 ? 2 : 0;
}
