void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct Save_140748000
{
    const char* szPath;                     // 0x000
    char pad008[0x38 - 0x08];
    char* pBuffer;                          // 0x038
    unsigned long long nSize;               // 0x040
    char pad048[0x380 - 0x48];
    int nState;                             // 0x380
};

// Unmounts the save data: it only forgets what was read.
// 0x0000000140748000
int sub_0000000140748000(Save_140748000* pSave)
{
    sub_0000000140B57020("SaveSystem", 4, "<>", 0, "Unmounting %s", pSave->szPath);
    pSave->nState = 1;
    pSave->pBuffer[0] = 0;
    pSave->nSize = 0;
    return 0;
}
