// Iblis-Codex PALETTE_LoadPaletteFiles (1.14d 0x004FB1E0, D2WinPalette.cpp), rewritten in D2R to load only the PL2 through the archive.
extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

struct tagPALETTEENTRY
{
    unsigned char peRed;
    unsigned char peGreen;
    unsigned char peBlue;
    unsigned char peFlags;
};

struct D2Palette256Strc
{
    unsigned char data[256];
};

struct D2TransPaletteStrc
{
    unsigned char data[65536];
};

struct D2PaletteTableStrc
{
    unsigned char* pTransPalettes[3];               // 0x00
    unsigned char* pShadowLightGammaPalettes[49];   // 0x18
    unsigned char* pStandardShiftPalettes[13];      // 0x1A0
    unsigned char* pScreenPalette;                  // 0x208
    unsigned char* pLuminancePalette;               // 0x210
    unsigned char* pDarkBlendPalette;               // 0x218
    unsigned char* pDarkenPalette;                  // 0x220
    unsigned char* pStandardColorsPalette;          // 0x228
    unsigned char* pRemap;                          // 0x230
    unsigned char* pRedPaletteMap;                  // 0x238
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct CallbackObject_140660330
{
    virtual void Destroy(int nFlags);
};

struct CallbackSlot_140660330
{
    unsigned long long nTagged;         // 0x00
    char aStorage[0x48];                // 0x08
};

void sub_000000014005EF70(CallbackSlot_140660330* pSlot);   // 0x000000014005EF70

struct FileRequest_140660330
{
    void* pPath;                        // 0x00
    unsigned long long nLength;         // 0x08
    long long nCapacity;                // 0x10
    char pad0x18[0xB8 - 0x18];
    unsigned char nPriority;            // 0xB8
    char pad0xB9[0xC0 - 0xB9];
    CallbackSlot_140660330 tCallback;   // 0xC0

    FileRequest_140660330(const char* szPath);
    ~FileRequest_140660330()
    {
        CallbackObject_140660330* pObject;
        if (*(unsigned char*)&tCallback & 1)
        {
            pObject = (CallbackObject_140660330*)(tCallback.nTagged & ~1ull);
            if (!pObject)
            {
                goto FreePath;
            }
        }
        else
        {
            pObject = (CallbackObject_140660330*)&tCallback;
        }
        pObject->Destroy(0);
        sub_000000014005EF70(&tCallback);
FreePath:
        if (nCapacity >= 0)
        {
            void* pMemory = pPath;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

void sub_0000000140064800(FileRequest_140660330* pRequest, const char* szPath);   // 0x0000000140064800

inline FileRequest_140660330::FileRequest_140660330(const char* szPath)
{
    sub_0000000140064800(this, szPath);
    nPriority = 100;
    tCallback.nTagged = 1;
}

struct RefCount_140660330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C
};

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pDest);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd, _InterlockedDecrement)

struct FileData_140660330
{
    int nStatus;                  // 0x00
    unsigned char* pData;         // 0x08
    unsigned long long nSize;     // 0x10
};

struct FileResult_140660330
{
    FileData_140660330* pFile;
    RefCount_140660330* pRef;
    void* pExtra;

    FileResult_140660330()
    {
    }

    ~FileResult_140660330()
    {
        if (pRef)
        {
            if (_InterlockedDecrement(&pRef->nUses) == 0)
            {
                pRef->Destroy();
                if (_InterlockedDecrement(&pRef->nWeaks) == 0)
                {
                    pRef->DeleteThis();
                }
            }
        }
    }
};

struct FileRef_140660330
{
    FileData_140660330* pFile;
    RefCount_140660330* pRef;

    FileRef_140660330(const FileResult_140660330& tOther)
    {
        pRef = tOther.pRef;
        pFile = tOther.pFile;
        if (pRef)
        {
            long nCount = pRef->nUses;
            for (;;)
            {
                if (nCount == 0)
                {
                    pFile = nullptr;
                    break;
                }
                long nOld = _InterlockedCompareExchange(&pRef->nUses, nCount + 1, nCount);
                if (nOld == nCount)
                {
                    break;
                }
                nCount = nOld;
            }
        }
    }

    ~FileRef_140660330()
    {
        if (pRef)
        {
            if (_InterlockedDecrement(&pRef->nUses) == 0)
            {
                pRef->Destroy();
                if (_InterlockedDecrement(&pRef->nWeaks) == 0)
                {
                    pRef->DeleteThis();
                }
            }
        }
    }
};

struct Archive_140660330
{
    __declspec(noalias) void LoadInto(FileResult_140660330* pResult, const FileRequest_140660330& tRequest, int nFlags);   // 0x000000014074A160

    // non-original: returns by value; with LTCG the caller knew the callee returns its result pointer
    FileResult_140660330 Load(const FileRequest_140660330& tRequest, int nFlags)
    {
        FileResult_140660330 tResult;
        LoadInto(&tResult, tRequest, nFlags);
        return tResult;
    }
};

Archive_140660330* sub_0000000140749CE0();   // 0x0000000140749CE0

unsigned char sub_0000000140660B20(unsigned char nRed, unsigned char nGreen, unsigned char nBlue);   // 0x0000000140660B20
void sub_00000001404B6750(tagPALETTEENTRY* pPalette);   // 0x00000001404B6750

extern tagPALETTEENTRY gatRGBAPalette[256];                 // 0x0000000141CB18F0
extern D2TransPaletteStrc gatTransPalette[3];               // 0x0000000141C818F0
extern D2Palette256Strc gatShadowsLightGammaPalette[49];    // 0x0000000141CB9CF0
extern unsigned char gabLuminancePalette[65536];            // 0x0000000141CDCDF0
extern unsigned char gabScreenPalette[65536];               // 0x0000000141CBCDF0
extern unsigned char gabStatesPalette[128][0x100];          // 0x0000000141CB1CF0
extern unsigned char gabDarkBlendPalette[65536];            // 0x0000000141CCCDF0
extern unsigned char gabDarkenPalette[256];                 // 0x0000000141C817F0
extern unsigned char gabStandardColorsPalette[39];          // 0x0000000141C817C8
extern D2Palette256Strc gatStandardShiftsPalette[13];       // 0x0000000141CECDF0
extern unsigned char gabPaletteRemap[256];                  // 0x0000000141E07BD0
extern unsigned char gabRedPaletteMap[256];                 // 0x0000000141E07CD0
extern D2PaletteTableStrc gtPaletteTables;                  // 0x0000000141D26FF8
extern D2PaletteTableStrc* gpPaletteTables;                 // 0x0000000141C817B0

// Iblis-Codex GetClosestColor (D2CMP FastCmp.cpp), inlined here by LTCG.
inline unsigned char GetClosestColor(const tagPALETTEENTRY* pPalette, unsigned int nCount, int nC0, int nC1, int nC2)
{
    unsigned int nBestDistance = 0xFFFFFFFF;
    unsigned int nBest = 0;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const int nDelta0 = pPalette[i].peRed - nC0;
        const int nDelta1 = pPalette[i].peGreen - nC1;
        const int nDelta2 = pPalette[i].peBlue - nC2;
        const unsigned int nDistance = nDelta2 * nDelta2 + nDelta1 * nDelta1 + nDelta0 * nDelta0;
        if (nDistance < nBestDistance)
        {
            nBest = i;
            nBestDistance = nDistance;
        }
    }
    return (unsigned char)nBest;
}

// Iblis-Codex D2GFX_SetPaletteTables, inlined here by LTCG.
inline void D2GFX_SetPaletteTables(D2PaletteTableStrc* pPaletteTables)
{
    gtPaletteTables = *pPaletteTables;
    gpPaletteTables = &gtPaletteTables;
}

// Iblis-Codex PALETTE_ApplyPaletteTables, inlined here by LTCG.
inline void PALETTE_ApplyPaletteTables()
{
    D2PaletteTableStrc tPaletteTable;

    for (int i = 0; i < 3; ++i)
    {
        tPaletteTable.pTransPalettes[i] = gatTransPalette[i].data;
    }

    for (int i = 0; i < 49; ++i)
    {
        tPaletteTable.pShadowLightGammaPalettes[i] = gatShadowsLightGammaPalette[i].data;
    }

    for (int i = 0; i < 13; ++i)
    {
        tPaletteTable.pStandardShiftPalettes[i] = gatStandardShiftsPalette[i].data;
    }

    tPaletteTable.pScreenPalette = gabScreenPalette;
    tPaletteTable.pLuminancePalette = gabLuminancePalette;
    tPaletteTable.pDarkBlendPalette = gabDarkBlendPalette;
    tPaletteTable.pDarkenPalette = gabDarkenPalette;
    tPaletteTable.pStandardColorsPalette = gabStandardColorsPalette;
    tPaletteTable.pRemap = gabPaletteRemap;
    tPaletteTable.pRedPaletteMap = gabRedPaletteMap;
    D2GFX_SetPaletteTables(&tPaletteTable);
}

// 0x0000000140660330
bool PALETTE_LoadPaletteFiles(const char* szPL2FileName)
{
    Archive_140660330* pArchive = sub_0000000140749CE0();
    FileRef_140660330 pFile = pArchive->Load(FileRequest_140660330(szPL2FileName), 0);
    if (pFile.pFile->nStatus != 3 || pFile.pFile->nSize != 0x6C327)
    {
        return false;
    }

    unsigned char* pTables = pFile.pFile->pData;
    memcpy(gatRGBAPalette, pTables, sizeof(gatRGBAPalette));
    memcpy(gatTransPalette, pTables + 0x3500, sizeof(gatTransPalette));
    memcpy(gatShadowsLightGammaPalette, pTables + 0x400, sizeof(gatShadowsLightGammaPalette));
    memcpy(gabLuminancePalette, pTables + 0x43500, sizeof(gabLuminancePalette));
    memcpy(gabScreenPalette, pTables + 0x33500, sizeof(gabScreenPalette));
    memcpy(&gatShadowsLightGammaPalette[32], pTables + 0x2400, 16 * sizeof(D2Palette256Strc));
    memcpy(&gatShadowsLightGammaPalette[48], pTables + 0x3400, sizeof(D2Palette256Strc));
    memcpy(gabStatesPalette, pTables + 0x53500, sizeof(gabStatesPalette));
    memcpy(gabDarkBlendPalette, pTables + 0x5B500, sizeof(gabDarkBlendPalette));
    memcpy(gabDarkenPalette, pTables + 0x6B500, sizeof(gabDarkenPalette));
    memcpy(gabStandardColorsPalette, pTables + 0x6B600, sizeof(gabStandardColorsPalette));
    memcpy(gatStandardShiftsPalette, pTables + 0x6B627, sizeof(gatStandardShiftsPalette));

    for (unsigned int i = 0; i < 256; ++i)
    {
        gatRGBAPalette[i].peFlags = 5;
    }

    tagPALETTEENTRY* pEntry = gatRGBAPalette;
    for (unsigned int i = 0; i < 256; ++i)
    {
        const unsigned char nEntryRed = pEntry->peRed;
        const int nScaledRed = 170 * nEntryRed / 100;
        const int nRed = nScaledRed > 255 ? 255 : nScaledRed;
        const int nScaledGreen = 170 * pEntry->peGreen / 100;
        const int nGreen = nScaledGreen > 255 ? 255 : nScaledGreen;
        const int nScaledBlue = 170 * pEntry->peBlue / 100;
        const int nBlue = nScaledBlue > 255 ? 255 : nScaledBlue;
        gabPaletteRemap[i] = sub_0000000140660B20(nRed, nGreen, nBlue);
        gabRedPaletteMap[i] = GetClosestColor(gatRGBAPalette, 0x100, nEntryRed, 0, 0);
        ++pEntry;
    }

    PALETTE_ApplyPaletteTables();
    sub_00000001404B6750(gatRGBAPalette);
    return true;
}
