struct Version_1408129D0
{
    unsigned int nBuild : 18;
    unsigned int nPatch : 6;
    unsigned int nMinor : 5;
    unsigned int nMajor : 3;
};
extern Version_1408129D0 g_0000000141D0B4F0;   // 0x0000000141D0B4F0

struct Writer_140817440;
struct Writer_140817440_VTable
{
    void* aSlots[9];                        // 0x00
    unsigned long long (*Write)(Writer_140817440* pThis, const void* pData, unsigned long long nSize);   // 0x48
};
struct Writer_140817440
{
    Writer_140817440_VTable* vtbl;          // 0x00
};

struct Items_1408129D0
{
    void** pData;                           // 0x00
    unsigned int nCount;                    // 0x08
};
struct File_1408129D0
{
    char aUnknown[0x18];                    // 0x00
    Items_1408129D0 tItems;                 // 0x18
    char aUnknown28[0x1C];                  // 0x28
    int nGenerator;                         // 0x44
};

struct Saver_1408129D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool SaveItem(Writer_140817440* pWriter, void* pItem, void* pContext, bool bFlag);   // 0x28
};

unsigned int sub_000000014080B450(char* pBuffer, const char* szFormat, ...);   // 0x000000014080B450

inline bool WriteText(Writer_140817440* pWriter, const char* pData, unsigned int nSize)
{
    unsigned long long (*pfnWrite)(Writer_140817440*, const void*, unsigned long long) = pWriter->vtbl->Write;
    return pfnWrite(pWriter, pData, nSize) == nSize;
}

// Writes the head of a text file (the version and which program made it), then every item.
// 0x00000001408129D0
bool sub_00000001408129D0(Saver_1408129D0* pSaver, Writer_140817440* pWriter, const File_1408129D0* pFile, void* pContext, bool bFlag)
{
    char szLine[0x80];
    unsigned int nLength = sub_000000014080B450(szLine, "Version = %d.%d.%d.%d;\n", g_0000000141D0B4F0.nMajor, g_0000000141D0B4F0.nMinor, g_0000000141D0B4F0.nPatch, g_0000000141D0B4F0.nBuild);
    if (!WriteText(pWriter, szLine, nLength))
        return false;
    const char* szGenerator = nullptr;
    switch (pFile->nGenerator)
    {
    case 'EKAB':
        szGenerator = "BAKER";
        break;
    case 'TIDE':
        szGenerator = "EDITOR";
        break;
    }
    if (szGenerator)
    {
        nLength = sub_000000014080B450(szLine, "Generator = %s;\n", szGenerator);
        if (!WriteText(pWriter, szLine, nLength))
            return false;
    }
    for (unsigned int i = 0; i < pFile->tItems.nCount; ++i)
        pSaver->SaveItem(pWriter, pFile->tItems.pData[i], pContext, bFlag);
    return true;
}
