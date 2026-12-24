extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pnSize);

// FILE_STANDARD_INFO
struct FileStandardInfo_140793760
{
    long long nAllocationSize;  // 0x00
    long long nEndOfFile;       // 0x08
    unsigned int nLinks;        // 0x10
    unsigned char bDeletePending;   // 0x14
    unsigned char bDirectory;   // 0x15
};

// GetFileInformationByHandleEx, looked up at run time.
typedef int (__stdcall* GetFileInformationByHandleEx_140793760)(void* hFile, int nClass, void* pInfo, unsigned int nSize);
extern GetFileInformationByHandleEx_140793760 g_0000000141CFAEA8;   // 0x0000000141CFAEA8

struct File_140793760
{
    char pad00[0x28];
    void* hFile;                // 0x28
};

// The file's size, or 0 when it cannot be read.
// 0x0000000140793760
long long sub_0000000140793760(File_140793760* pThis)
{
    void* hFile = pThis->hFile;
    if (g_0000000141CFAEA8)
    {
        FileStandardInfo_140793760 tInfo;
        if (g_0000000141CFAEA8(hFile, 1, &tInfo, sizeof(tInfo)))
            return tInfo.nEndOfFile;
    }
    else
    {
        long long nSize;
        if (GetFileSizeEx(hFile, &nSize))
            return nSize;
    }
    return 0;
}
