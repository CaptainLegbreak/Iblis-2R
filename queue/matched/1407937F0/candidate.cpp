// 0x00000001407937F0  reads a file's creation, access and modification times as Unix milliseconds (modification is
// the later of the write and change times; a missing creation time takes the modification time). Without
// GetFileInformationByHandleEx it falls back to GetFileTime's raw FILETIMEs.
extern "C" __declspec(dllimport) int __stdcall GetFileTime(void* hFile, void* pCreationTime, void* pLastAccessTime, void* pLastWriteTime);

// FILE_BASIC_INFO
struct FileBasicInfo_1407937F0
{
    unsigned long long nCreationTime;       // 0x00
    unsigned long long nLastAccessTime;     // 0x08
    unsigned long long nLastWriteTime;      // 0x10
    unsigned long long nChangeTime;         // 0x18
    unsigned int nFileAttributes;           // 0x20
};

// GetFileInformationByHandleEx, looked up at run time.
typedef int (__stdcall* GetFileInformationByHandleEx_140793760)(void* hFile, int nClass, void* pInfo, unsigned int nSize);
extern GetFileInformationByHandleEx_140793760 g_0000000141CFAEA8;   // 0x0000000141CFAEA8

struct FileTimes_1407937F0
{
    unsigned long long nCreated;            // 0x00
    unsigned long long nAccessed;           // 0x08
    unsigned long long nModified;           // 0x10
};

struct File_1407937F0
{
    char pad00[0x38];
    void* hFile;                            // 0x38
};

static inline unsigned long long FileTimeToUnixMs(unsigned long long nFileTime)
{
    return nFileTime / 10000 - 11644473600000ull;
}

// 0x00000001407937F0
void sub_00000001407937F0(File_1407937F0* pThis, FileTimes_1407937F0* pTimes)
{
    void* hFile = pThis->hFile;
    if (g_0000000141CFAEA8)
    {
        FileBasicInfo_1407937F0 tInfo;
        if (g_0000000141CFAEA8(hFile, 0, &tInfo, sizeof(tInfo)))
        {
            pTimes->nCreated = FileTimeToUnixMs(tInfo.nCreationTime);
            pTimes->nAccessed = FileTimeToUnixMs(tInfo.nLastAccessTime);
            pTimes->nModified = FileTimeToUnixMs(tInfo.nLastWriteTime <= tInfo.nChangeTime ? tInfo.nChangeTime : tInfo.nLastWriteTime);
            if (!pTimes->nCreated)
                pTimes->nCreated = pTimes->nModified;
        }
    }
    else
        GetFileTime(hFile, &pTimes->nCreated, &pTimes->nAccessed, &pTimes->nModified);
}
