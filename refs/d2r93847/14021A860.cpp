// Based on Iblis-Codex DATATBLS_LoadLowQualityItemsTxt (Source/D2Common/DATATBLS/ItemsTbls.cpp). D2R compiles the
// txt through a row callback into a blz::vector of 0x22-byte records (Name, then the string id at +0x20), moves it
// into the data-table set (+0x1688) and resolves each name through the string table. Same shape as the verified
// experience loader (0x14030B900): the functor is built by hand in the blz::function storage, its vtable
// (0x141CFD778) written as a marked global.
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

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140320F80

struct D2TxtRowCallback
{
    union
    {
        void* aInlineData[5];
        unsigned long long nTaggedObject;
    };
};

void* D2TxtRowCallback_Allocate(D2TxtRowCallback* pCallback, Size nSize, Size nAlign, bool bInline);   // 0x00000001402FE2F0
extern const void* const gpLowQualityItemsRowFunctorVTable[];   // 0x0000000141CFD778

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

unsigned short sub_0000000140319556_Unknown(D2StringView* pString);

struct D2LowQualityItemsTxt
{
    char szName[0x20];                               // +0x00
    unsigned short wTblId;                           // +0x20
};

struct D2DataTables
{
    unsigned char pad0x00[0x1688];
    D2TxtRowVector lowQualityItems;                  // +0x1688
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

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

// 0x00000001403193B0
void DATATBLS_LoadLowQualityItemsTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);

    D2BinFieldStrc pTbl[] =
    {
        { "Name", 1, 31, 0, nullptr },
        { "end", 0, 0, 0, nullptr },
    };

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback;
        tCallback.nTaggedObject = 1;
        void** pFunctor = static_cast<void**>(D2TxtRowCallback_Allocate(&tCallback, 0x10, 8, true));
        pFunctor[1] = &tRows;
        pFunctor[0] = const_cast<void**>(gpLowQualityItemsRowFunctorVTable);
        DATATBLS_CompileTxt(nDataSet, "lowqualityitems", "lowqualityitems", "lowqualityitems", pTbl, 0x22, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom(&tResult, &tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pLowQualityItems = &pDataTables->lowQualityItems;
        if (pLowQualityItems != &tResult)
        {
            if (pLowQualityItems->nCapacity >= 0)
            {
                void* pMemory = pLowQualityItems->pData;
                DamageAllocator* pAllocator = FOG_GetAllocator();
                pAllocator->pVTable->pfFree(pAllocator, pMemory);
                pLowQualityItems->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom(pLowQualityItems, &tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, tResult.pData);
        }
    }

    D2TxtRowVector* pLowQualityItems = &pDataTables->lowQualityItems;
    D2LowQualityItemsTxt* pRecord = (D2LowQualityItemsTxt*)pLowQualityItems->pData;
    D2LowQualityItemsTxt* pEnd = pRecord + pLowQualityItems->nSize;
    for (; pRecord != pEnd; ++pRecord)
    {
        D2StringView tName(pRecord->szName);
        pRecord->wTblId = sub_0000000140319556_Unknown(&tName);
    }
}
