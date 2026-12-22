// 0x0000000140804910  reads a file's creation, access and modification times as Unix milliseconds (modification is
// the later of the write and change times; a missing creation time takes the modification time). Without
// GetFileInformationByHandleEx it falls back to GetFileTime's raw FILETIMEs.
extern "C" __declspec(dllimport) int __stdcall GetFileTime(void* hFile, void* pCreationTime, void* pLastAccessTime, void* pLastWriteTime);

// FILE_BASIC_INFO
struct FileBasicInfo_140804910
{
    unsigned long long nCreationTime;       // 0x00
    unsigned long long nLastAccessTime;     // 0x08
    unsigned long long nLastWriteTime;      // 0x10
    unsigned long long nChangeTime;         // 0x18
    unsigned int nFileAttributes;           // 0x20
};

// GetFileInformationByHandleEx, looked up at run time.
typedef int (__stdcall* GetFileInformationByHandleEx_140804880)(void* hFile, int nClass, void* pInfo, unsigned int nSize);
extern GetFileInformationByHandleEx_140804880 g_0000000141DEA0B0;   // 0x0000000141DEA0B0

struct FileTimes_140804910
{
    unsigned long long nCreated;            // 0x00
    unsigned long long nAccessed;           // 0x08
    unsigned long long nModified;           // 0x10
};

struct File_140804910
{
    char pad00[0x38];
    void* hFile;                            // 0x38
};

static inline unsigned long long FileTimeToUnixMs(unsigned long long nFileTime)
{
    return nFileTime / 10000 - 11644473600000ull;
}

// 0x0000000140804910
void sub_0000000140804910(File_140804910* pThis, FileTimes_140804910* pTimes)
{
    void* hFile = pThis->hFile;
    if (g_0000000141DEA0B0)
    {
        FileBasicInfo_140804910 tInfo;
        if (g_0000000141DEA0B0(hFile, 0, &tInfo, sizeof(tInfo)))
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
