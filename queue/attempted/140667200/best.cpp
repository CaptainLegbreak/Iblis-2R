// FONT_BuildFontTablePath (D2WinFont.cpp). Iblis-Codex's 1.14d body (0x00501490, credit Codex) builds the .tbl path;
// in D2R it is inlined into this loader, which reads the font's table into a zeroed block from the default allocator
// (a lazily set up function-local allocator object) and points the font entry at its glyphs.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(size_t nSize, size_t nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct D2DefaultAllocatorStrc
{
    const void* pVtbl;                      // 0x00
};

struct D2ArchiveFileStrc;

struct D2ArchiveStrc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void CloseFile(D2ArchiveFileStrc* pFile);
};

struct D2ArchiveFileStrc
{
    virtual void Slot0();
    virtual void Read(void* pBuffer, size_t* pSize);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t GetSize();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual D2ArchiveStrc* GetArchive();
};

struct D2FontTableStrc
{
    uint8_t* pData;                         // 0x00
    uint8_t* pHeader;                       // 0x08
    uint8_t* pChars;                        // 0x10
    char unk0x18[0x28 - 0x18];
};

extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
int sub_00000001400B2540(char* szDest, const char* szFormat, ...);   // 0x00000001400B2540
int sub_000000014005FAE0(char* szBuffer, size_t nBufferSize, const char* szFormat, ...);   // 0x000000014005FAE0
D2ArchiveFileStrc* sub_0000000140752630(const char* szFile);   // 0x0000000140752630
extern bool gbKoreanFonts;   // 0x0000000141E07BCD
extern const char* const gaFontNames[];   // 0x0000000141577A90
extern char gszFontLanguage[];   // 0x0000000141E07F08
extern D2FontTableStrc gaFontTables[];   // 0x0000000141D39DE8
extern const void* const g_000000014169B820[];   // 0x000000014169B820
extern D2DefaultAllocatorStrc gtDefaultAllocator;   // 0x0000000141E3F448
extern D2AllocatorStrc* gpDefaultAllocator;   // 0x0000000141E3F510

inline D2AllocatorStrc* ALLOCATOR_GetDefault()
{
    if (!gpDefaultAllocator)
    {
        gtDefaultAllocator.pVtbl = g_000000014169B820;
        gpDefaultAllocator = (D2AllocatorStrc*)&gtDefaultAllocator;
    }
    return gpDefaultAllocator;
}

inline void FONT_FreeTable(int nFont, uint8_t* pNew)
{
    uint8_t* pOld = gaFontTables[nFont].pData;
    gaFontTables[nFont].pData = pNew;
    if (pOld)
    {
        ALLOCATOR_GetDefault()->Free(pOld);
    }
}

// 0x0000000140667200
void FONT_BuildFontTablePath(int nFont)
{
    char szFile[0x50];
    char szPath[0x104];

    const int nLength = sub_00000001400B2540(szPath, "%s\\%s\\", "data\\local", "font");
    D2_ASSERT((unsigned int)(nLength + 20) < sizeof(szFile));

    const char* szLanguage = gszFontLanguage;
    if (gbKoreanFonts)
    {
        szLanguage = nFont == 13 ? "KOR\\" : gszFontLanguage;
    }
    sub_000000014005FAE0(szFile, sizeof(szFile), "%s%s%s.tbl", szPath, szLanguage, gaFontNames[nFont]);

    FONT_FreeTable(nFont, nullptr);

    D2ArchiveFileStrc* pFile = sub_0000000140752630(szFile);
    if (!pFile)
    {
        return;
    }

    size_t nSize = pFile->GetSize();
    uint8_t* pData = (uint8_t*)ALLOCATOR_GetDefault()->Alloc(nSize ? nSize : 1, 16);
    if (pData)
    {
        memset(pData, 0, nSize);
    }
    else
    {
        pData = nullptr;
    }
    FONT_FreeTable(nFont, pData);

    size_t nRead = nSize;
    pFile->Read(gaFontTables[nFont].pData, &nRead);
    pFile->GetArchive()->CloseFile(pFile);

    gaFontTables[nFont].pHeader = gaFontTables[nFont].pData;
    gaFontTables[nFont].pChars = gaFontTables[nFont].pData + 12;
}
