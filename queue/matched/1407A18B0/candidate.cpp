struct Version_1407A18B0
{
    unsigned int nBuild : 18;
    unsigned int nPatch : 6;
    unsigned int nMinor : 5;
    unsigned int nMajor : 3;
};
extern Version_1407A18B0 g_0000000141C1C2B0;   // 0x0000000141C1C2B0

struct Writer_1407A6320;
struct Writer_1407A6320_VTable
{
    void* aSlots[9];                        // 0x00
    unsigned long long (*Write)(Writer_1407A6320* pThis, const void* pData, unsigned long long nSize);   // 0x48
};
struct Writer_1407A6320
{
    Writer_1407A6320_VTable* vtbl;          // 0x00
};

struct Items_1407A18B0
{
    void** pData;                           // 0x00
    unsigned int nCount;                    // 0x08
};
struct File_1407A18B0
{
    char aUnknown[0x18];                    // 0x00
    Items_1407A18B0 tItems;                 // 0x18
    char aUnknown28[0x1C];                  // 0x28
    int nGenerator;                         // 0x44
};

struct Saver_1407A18B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool SaveItem(Writer_1407A6320* pWriter, void* pItem, void* pContext, bool bFlag);   // 0x28
};

unsigned int sub_000000014079A330(char* pBuffer, const char* szFormat, ...);   // 0x000000014079A330

inline bool WriteText(Writer_1407A6320* pWriter, const char* pData, unsigned int nSize)
{
    unsigned long long (*pfnWrite)(Writer_1407A6320*, const void*, unsigned long long) = pWriter->vtbl->Write;
    return pfnWrite(pWriter, pData, nSize) == nSize;
}

// Writes the head of a text file (the version and which program made it), then every item.
// 0x00000001407A18B0
bool sub_00000001407A18B0(Saver_1407A18B0* pSaver, Writer_1407A6320* pWriter, const File_1407A18B0* pFile, void* pContext, bool bFlag)
{
    char szLine[0x80];
    unsigned int nLength = sub_000000014079A330(szLine, "Version = %d.%d.%d.%d;\n", g_0000000141C1C2B0.nMajor, g_0000000141C1C2B0.nMinor, g_0000000141C1C2B0.nPatch, g_0000000141C1C2B0.nBuild);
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
        nLength = sub_000000014079A330(szLine, "Generator = %s;\n", szGenerator);
        if (!WriteText(pWriter, szLine, nLength))
            return false;
    }
    for (unsigned int i = 0; i < pFile->tItems.nCount; ++i)
        pSaver->SaveItem(pWriter, pFile->tItems.pData[i], pContext, bFlag);
    return true;
}
