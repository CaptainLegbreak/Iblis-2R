// 0x000000014031B6F0  D2Common\src\DataTbls\ItemTbls.cpp
// Based on Iblis-Codex DATATBLS_LoadRunesTxt (1.14d 0x006394A0). D2R adds the ladder columns
// (disallowCraftingInLadder/NonLadder bits at +0xE4, first/lastLadderSeason at +0x40/+0x42), reads runessrv for the
// server, and compiles through a row callback into a blz::vector of 0xE8-byte records moved into the data tables
// (+0x1860). The shape follows the verified loaders 0x14030B900 and 0x1403193B0: the functor is built by hand and
// its vtable (0x141CFD928) is a marked global. Each name is then resolved through the string table.
using Size = unsigned long long;
extern "C" Size strlen(const char* szString);

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2BinFieldStrc
{
    const char* szFieldName;
    int nFieldType;
    int nFieldLength;
    Size nFieldOffset;
    void* pLinkField;
};

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140320DC0

struct D2TxtRowCallback
{
    union
    {
        void* aInlineData[5];
        unsigned long long nTaggedObject;
    };
};

void* D2TxtRowCallback_Allocate(D2TxtRowCallback* pCallback, Size nSize, Size nAlign, bool bInline);   // 0x00000001402FE2F0
extern const void* const gpRunesRowFunctorVTable[];   // 0x0000000141CFD928

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable,
                         D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback);

static __forceinline Size StringLength(const char* szString);

struct D2StringView
{
    const char* pData;
    Size nLength;

    __forceinline D2StringView(const char* szString)
    {
        pData = szString;
        nLength = StringLength(szString);
    }
};

unsigned short sub_000000014031C0DB_Unknown(D2StringView* pString);

struct D2RunesTxt
{
    char szName[0x40];                               // +0x00
    char _unk0x40[0x6];
    unsigned short wStringId;                        // +0x46
    char _unk0x48[0xA0];
};

struct D2DataTables
{
    unsigned char pad0x0000[0x220];
    void* pItemsLinker;                              // +0x220
    unsigned char pad0x0228[0x58];
    void* pRunesLinker;                              // +0x280
    unsigned char pad0x0288[0x10B8];
    void* pItemTypesLinker;                          // +0x1340
    unsigned char pad0x1348[0x518];
    D2TxtRowVector runes;                            // +0x1860
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void* sub_0000000140A11FA0(const char* szFile, int nLine);   // 0x0000000140A11FA0
int sub_00000001403203E0(void* pLinker, char* szText, int* pValue, int nRow);   // 0x00000001403203E0
int sub_0000000140320310(void* pLinker, char* szText, int* pValue, int nRow);   // 0x0000000140320310

static __forceinline Size StringLength(const char* szString)
{
    Size nLength;
    if (*szString != 0)
    {
        nLength = strlen(szString);
    }
    else
    {
        nLength = 0;
    }
    return nLength;
}

// 0x000000014031B6F0
void DATATBLS_LoadRunesTxt(unsigned char nDataSet, bool bServer)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);

    D2BinFieldStrc pTbl[] =
    {
        { "name", 1, 63, 0x00, nullptr },
        { "complete", 4, 0, 0x44, nullptr },
        { "disallowCraftingInLadder", 29, 1, 0xE4, nullptr },
        { "disallowCraftingInNonLadder", 29, 2, 0xE4, nullptr },
        { "firstLadderSeason", 3, 0, 0x40, nullptr },
        { "lastLadderSeason", 3, 0, 0x42, nullptr },
        { "itype1", 15, 0, 0x4A, &pDataTables->pItemTypesLinker },
        { "itype2", 15, 0, 0x4C, &pDataTables->pItemTypesLinker },
        { "itype3", 15, 0, 0x4E, &pDataTables->pItemTypesLinker },
        { "itype4", 15, 0, 0x50, &pDataTables->pItemTypesLinker },
        { "itype5", 15, 0, 0x52, &pDataTables->pItemTypesLinker },
        { "itype6", 15, 0, 0x54, &pDataTables->pItemTypesLinker },
        { "etype1", 15, 0, 0x56, &pDataTables->pItemTypesLinker },
        { "etype2", 15, 0, 0x58, &pDataTables->pItemTypesLinker },
        { "etype3", 15, 0, 0x5A, &pDataTables->pItemTypesLinker },
        { "rune1", 11, 0, 0x5C, &pDataTables->pItemsLinker },
        { "rune2", 11, 0, 0x60, &pDataTables->pItemsLinker },
        { "rune3", 11, 0, 0x64, &pDataTables->pItemsLinker },
        { "rune4", 11, 0, 0x68, &pDataTables->pItemsLinker },
        { "rune5", 11, 0, 0x6C, &pDataTables->pItemsLinker },
        { "rune6", 11, 0, 0x70, &pDataTables->pItemsLinker },
        { "t1code1", 28, 0, 0x74, reinterpret_cast<void*>(sub_00000001403203E0) },
        { "t1param1", 28, 0, 0x78, reinterpret_cast<void*>(sub_0000000140320310) },
        { "t1min1", 2, 0, 0x7C, nullptr },
        { "t1max1", 2, 0, 0x80, nullptr },
        { "t1code2", 28, 0, 0x84, reinterpret_cast<void*>(sub_00000001403203E0) },
        { "t1param2", 28, 0, 0x88, reinterpret_cast<void*>(sub_0000000140320310) },
        { "t1min2", 2, 0, 0x8C, nullptr },
        { "t1max2", 2, 0, 0x90, nullptr },
        { "t1code3", 28, 0, 0x94, reinterpret_cast<void*>(sub_00000001403203E0) },
        { "t1param3", 28, 0, 0x98, reinterpret_cast<void*>(sub_0000000140320310) },
        { "t1min3", 2, 0, 0x9C, nullptr },
        { "t1max3", 2, 0, 0xA0, nullptr },
        { "t1code4", 28, 0, 0xA4, reinterpret_cast<void*>(sub_00000001403203E0) },
        { "t1param4", 28, 0, 0xA8, reinterpret_cast<void*>(sub_0000000140320310) },
        { "t1min4", 2, 0, 0xAC, nullptr },
        { "t1max4", 2, 0, 0xB0, nullptr },
        { "t1code5", 28, 0, 0xB4, reinterpret_cast<void*>(sub_00000001403203E0) },
        { "t1param5", 28, 0, 0xB8, reinterpret_cast<void*>(sub_0000000140320310) },
        { "t1min5", 2, 0, 0xBC, nullptr },
        { "t1max5", 2, 0, 0xC0, nullptr },
        { "t1code6", 28, 0, 0xC4, reinterpret_cast<void*>(sub_00000001403203E0) },
        { "t1param6", 28, 0, 0xC8, reinterpret_cast<void*>(sub_0000000140320310) },
        { "t1min6", 2, 0, 0xCC, nullptr },
        { "t1max6", 2, 0, 0xD0, nullptr },
        { "t1code7", 28, 0, 0xD4, reinterpret_cast<void*>(sub_00000001403203E0) },
        { "t1param7", 28, 0, 0xD8, reinterpret_cast<void*>(sub_0000000140320310) },
        { "t1min7", 2, 0, 0xDC, nullptr },
        { "t1max7", 2, 0, 0xE0, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

#line 2316 "D2Common\\src\\DataTbls\\ItemTbls.cpp"
    pDataTables->pRunesLinker = sub_0000000140A11FA0(__FILE__, __LINE__);

    {
        const char* szName = bServer ? "runessrv" : "runes";
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback;
        tCallback.nTaggedObject = 1;
        void** pFunctor = static_cast<void**>(D2TxtRowCallback_Allocate(&tCallback, 0x10, 8, true));
        pFunctor[1] = &tRows;
        pFunctor[0] = const_cast<void**>(gpRunesRowFunctorVTable);
        DATATBLS_CompileTxt(nDataSet, szName, szName, szName, pTbl, 0xE8, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom(&tResult, &tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pRunes = &pDataTables->runes;
        if (pRunes != &tResult)
        {
            if (pRunes->nCapacity >= 0)
            {
                void* pMemory = pRunes->pData;
                DamageAllocator* pAllocator = FOG_GetAllocator();
                pAllocator->pVTable->pfFree(pAllocator, pMemory);
                pRunes->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom(pRunes, &tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, tResult.pData);
        }
    }

    D2TxtRowVector* pRunes = &pDataTables->runes;
    D2RunesTxt* pRecord = (D2RunesTxt*)pRunes->pData;
    D2RunesTxt* pEnd = pRecord + pRunes->nSize;
    for (; pRecord != pEnd; ++pRecord)
    {
        D2StringView tName(pRecord->szName);
        pRecord->wStringId = sub_000000014031C0DB_Unknown(&tName);
    }
}
