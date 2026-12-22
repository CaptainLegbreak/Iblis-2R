extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
void sub_00000001407C33B0(char* szPath);   // 0x00000001407C33B0
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
unsigned long sub_0000000140BC6340(const char* szPath);   // 0x0000000140BC6340

struct SaveFile_1407CA0E0
{
    void* pLock;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    const char* szName;                     // 0x20
    char aUnk28[0x30];                      // 0x28
    int nState;                             // 0x58

    void Cancel()
    {
        AcquireSRWLockExclusive(this);
        nState = 5;
        p10 = nullptr;
        ReleaseSRWLockExclusive(this);
    }
};

struct Owner_1407CA0E0
{
    char aUnk000[0x360];                    // 0x000
    SaveFile_1407CA0E0** pFiles;            // 0x360
    unsigned long long nFiles;              // 0x368
    char aUnk370[0xC];                      // 0x370
    unsigned char nFlags;                   // 0x37C
    char aUnk37D[0x13];                     // 0x37D
    bool bBusy;                             // 0x390

    void DeleteFiles();
};

// Cancels every save file's pending work and, unless flag 1 is set, deletes the files from the save folder.
// 0x00000001407CA0E0
void Owner_1407CA0E0::DeleteFiles()
{
    for (SaveFile_1407CA0E0 **p = pFiles, **pEnd = pFiles + nFiles; p != pEnd; ++p)
        (*p)->Cancel();
    if (!(nFlags & 1))
    {
        char szFolder[0x30C];
        bBusy = true;
        sub_00000001407C33B0(szFolder);
        SaveFile_1407CA0E0** pLast = pFiles + nFiles;
        for (SaveFile_1407CA0E0** p = pFiles; p != pLast; ++p)
        {
            char szPath[0x30C];
            sub_0000000140BC6E70(szPath, 0x30C, szFolder, (*p)->szName);
            sub_0000000140BC6340(szPath);
        }
    }
    bBusy = false;
}
