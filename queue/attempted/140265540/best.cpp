#include "D2Assert.h"
using Size = unsigned long long;
extern "C" Size strlen(const char* szString);

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVtbl;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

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

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140266EE0

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRunesRowFunctorVTable[]; // 0x00000001417281D8

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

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

struct sub_00000001404C3BF0_Key
{
    sub_00000001404C3BF0_Key(const char*text){pFirst=(void*)text;pSecond=(void*)StringLength(text);}
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};

struct sub_00000001404C3BF0_Entry
{
    char aUnk00[0x18];
    unsigned short nValue;   // 0x18
};

struct sub_00000001404C3BF0_Result
{
    sub_00000001404C3BF0_Entry* pEntry;   // 0x00
    void* pNode;                          // 0x08
    void* aUnk10[2];                      // 0x10
};

struct sub_00000001404C3BF0_Table
{
    char aUnk00[0x20];
    sub_00000001404C3BF0_Result Find(const sub_00000001404C3BF0_Key& tKey);   // 0x00000001404C4480
};

extern bool g_0000000141EDB11E;   // 0x0000000141EDB11E
extern sub_00000001404C3BF0_Table g_00000001419F95B0;   // 0x00000001419F95B0
extern sub_00000001404C3BF0_Table g_00000001419F95D0;   // 0x00000001419F95D0
extern unsigned short g_000000014198E774;   // 0x000000014198E774

// iblis: differs same16B key ABI passed by readonly-reference physicalpointer, actual32B Result retained; key unusedafterFind, no purity/clobber/callee-body claim. New validated23D9F0 StringView constructor boundary.
// Looks the key up in one of two tables and returns the entry's value, or the default.
__forceinline unsigned short StringId(const sub_00000001404C3BF0_Key& key)
{
    sub_00000001404C3BF0_Table* pTable = g_0000000141EDB11E ? &g_00000001419F95B0 : &g_00000001419F95D0;
    sub_00000001404C3BF0_Result tResult = pTable->Find(key);
    if (tResult.pEntry)
        return tResult.pEntry->nValue;
    return g_000000014198E774;
}


struct D2RunesTxt
{
    char szName[0x40];                               // +0x00
    char _unk0x40[0x6];
    unsigned short wStringId;                        // +0x46
    char _unk0x48[0xA0];
};

struct D2DataTables {
 char gap[0x258];void* pItemsLinker;
 char gap2[0x2B8-0x260];void* pRunesLinker;
 char gap3[0x1360-0x2C0];void* pItemTypesLinker;
 char gap4[0x1880-0x1368];D2TxtRowVector runes;
};
struct D2DataTablesSlotStrc {D2DataTables* tables;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
void* sub_00000001407D2ED0(); // 0x00000001407D2ED0
void sub_000000014025BE40(unsigned char,const char*,void*,int); // 0x000000014025BE40
void sub_000000014025BD40(unsigned char,const char*,void*,int); // 0x000000014025BD40
// iblis: differs supported schema callback physical parameter view, actual body opaque.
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

// Actual current no-argument linker creation proven by full supporteddata loader counterparts; no file/line setups.
// Plain actual32B schema and typedactive16BFunctor inside40Bcallback; all original data operations retained.
// 0x0000000140265540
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
        { "t1code1", 28, 0, 0x74, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "t1param1", 28, 0, 0x78, reinterpret_cast<void*>(sub_000000014025BD40) },
        { "t1min1", 2, 0, 0x7C, nullptr },
        { "t1max1", 2, 0, 0x80, nullptr },
        { "t1code2", 28, 0, 0x84, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "t1param2", 28, 0, 0x88, reinterpret_cast<void*>(sub_000000014025BD40) },
        { "t1min2", 2, 0, 0x8C, nullptr },
        { "t1max2", 2, 0, 0x90, nullptr },
        { "t1code3", 28, 0, 0x94, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "t1param3", 28, 0, 0x98, reinterpret_cast<void*>(sub_000000014025BD40) },
        { "t1min3", 2, 0, 0x9C, nullptr },
        { "t1max3", 2, 0, 0xA0, nullptr },
        { "t1code4", 28, 0, 0xA4, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "t1param4", 28, 0, 0xA8, reinterpret_cast<void*>(sub_000000014025BD40) },
        { "t1min4", 2, 0, 0xAC, nullptr },
        { "t1max4", 2, 0, 0xB0, nullptr },
        { "t1code5", 28, 0, 0xB4, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "t1param5", 28, 0, 0xB8, reinterpret_cast<void*>(sub_000000014025BD40) },
        { "t1min5", 2, 0, 0xBC, nullptr },
        { "t1max5", 2, 0, 0xC0, nullptr },
        { "t1code6", 28, 0, 0xC4, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "t1param6", 28, 0, 0xC8, reinterpret_cast<void*>(sub_000000014025BD40) },
        { "t1min6", 2, 0, 0xCC, nullptr },
        { "t1max6", 2, 0, 0xD0, nullptr },
        { "t1code7", 28, 0, 0xD4, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "t1param7", 28, 0, 0xD8, reinterpret_cast<void*>(sub_000000014025BD40) },
        { "t1min7", 2, 0, 0xDC, nullptr },
        { "t1max7", 2, 0, 0xE0, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    pDataTables->pRunesLinker = sub_00000001407D2ED0();
    D2TxtRowVector* pRunes; // actual published vector pointer lifetime, assigned at real publication phase.

    {
        // Current full caller contains only runes, no server-mode branch or incoming-DL read.
        const char* szName="runes";
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRunesRowFunctorVTable,&tRows);
        DATATBLS_CompileTxt(nDataSet, szName, szName, szName, pTbl, 0xE8, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom(&tResult, &tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        pRunes = &pDataTables->runes;
        if (pRunes != &tResult)
        {
            if (pRunes->nCapacity >= 0)
            {
                void* pMemory = pRunes->pData;
                IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
                pAllocator->pVtbl->pfFree(pAllocator, pMemory);
                pRunes->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom(pRunes, &tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }

    D2RunesTxt* pRecord = (D2RunesTxt*)pRunes->pData;
    D2RunesTxt* pEnd = pRecord + pRunes->nSize;
    for (; pRecord != pEnd; ++pRecord)
    {
        sub_00000001404C3BF0_Key tName(pRecord->szName);
        pRecord->wStringId = StringId(tName);
    }
}

