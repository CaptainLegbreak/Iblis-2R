// 0x0000000140391E60  DATATBLS_LoadShrinesTxt
// Txt loader in the shape of the verified 0x1403193B0 / 0x14031B6F0: field table (read from the image), row
// callback functor built by hand, the compiled rows moved into the data tables.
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

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140332A10

struct D2TxtRowCallback
{
    union
    {
        void* aInlineData[5];
        unsigned long long nTaggedObject;
    };
};

void* D2TxtRowCallback_Allocate(D2TxtRowCallback* pCallback, Size nSize, Size nAlign, bool bInline);   // 0x00000001402FE2F0
extern const void* const gpRowFunctorVTable[];   // 0x0000000141D06148

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable,
                         D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback);

struct D2DataTables
{
    unsigned char pad0x0[0x19B0];
    D2TxtRowVector tTable;   // +0x19B0
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int sub_0000000140308BE0(void* pLinker, char* szText, int* pValue, int nRow);   // 0x0000000140308BE0
int sub_0000000140308BE0(void* pLinker, char* szText, int* pValue, int nRow);   // 0x0000000140308BE0
void* sub_0000000140A11FA0(const char* szFile, int nLine);   // 0x0000000140A11FA0

// 0x0000000140391E60
void DATATBLS_LoadShrinesTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "Code", 4, 0, 0x00, nullptr },
        { "Arg0", 2, 0, 0x04, nullptr },
        { "Arg1", 2, 0, 0x08, nullptr },
        { "Duration in frames", 2, 0, 0x0C, nullptr },
        { "reset time in minutes", 4, 0, 0x10, nullptr },
        { "StringName", 24, 0, 0x12, reinterpret_cast<void*>(sub_0000000140308BE0) },
        { "StringPhrase", 24, 0, 0x14, reinterpret_cast<void*>(sub_0000000140308BE0) },
        { "effectclass", 4, 0, 0x16, nullptr },
        { "LevelMin", 2, 0, 0x18, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback;
        tCallback.nTaggedObject = 1;
        void** pFunctor = static_cast<void**>(D2TxtRowCallback_Allocate(&tCallback, 0x10, 8, true));
        pFunctor[1] = &tRows;
        pFunctor[0] = const_cast<void**>(gpRowFunctorVTable);
        DATATBLS_CompileTxt(nDataSet, "shrines", "shrines", "shrines", pTbl, 0x1C, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom(&tResult, &tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pTarget = &pDataTables->tTable;
        if (pTarget != &tResult)
        {
            if (pTarget->nCapacity >= 0)
            {
                void* pMemory = pTarget->pData;
                DamageAllocator* pAllocator = FOG_GetAllocator();
                pAllocator->pVTable->pfFree(pAllocator, pMemory);
                pTarget->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom(pTarget, &tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, tResult.pData);
        }
    }
}
