extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
void sub_00000001407527E0(char* szPath);   // 0x00000001407527E0
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
unsigned long sub_0000000140B4BFA0(const char* szPath);   // 0x0000000140B4BFA0

struct SaveFile_140759340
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

struct Owner_140759340
{
    char aUnk000[0x360];                    // 0x000
    SaveFile_140759340** pFiles;            // 0x360
    unsigned long long nFiles;              // 0x368
    char aUnk370[0xC];                      // 0x370
    unsigned char nFlags;                   // 0x37C
    char aUnk37D[0x13];                     // 0x37D
    bool bBusy;                             // 0x390

    void DeleteFiles();
};

// Cancels every save file's pending work and, unless flag 1 is set, deletes the files from the save folder.
// 0x0000000140759340
void Owner_140759340::DeleteFiles()
{
    for (SaveFile_140759340 **p = pFiles, **pEnd = pFiles + nFiles; p != pEnd; ++p)
        (*p)->Cancel();
    if (!(nFlags & 1))
    {
        char szFolder[0x30C];
        bBusy = true;
        sub_00000001407527E0(szFolder);
        SaveFile_140759340** pLast = pFiles + nFiles;
        for (SaveFile_140759340** p = pFiles; p != pLast; ++p)
        {
            char szPath[0x30C];
            sub_0000000140B4CA00(szPath, 0x30C, szFolder, (*p)->szName);
            sub_0000000140B4BFA0(szPath);
        }
    }
    bBusy = false;
}
