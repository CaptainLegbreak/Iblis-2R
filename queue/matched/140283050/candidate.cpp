// Loads soundenviron: the sound environments, keyed by their Handle, with links into the sound table.
using Size = unsigned long long;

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
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct D2BinFieldStrc {const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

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

struct Array_140220B40;
void D2TxtRowVector_MoveFrom(Array_140220B40* pThis, Array_140220B40* pOther);   // 0x0000000140220B40

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpSoundEnvironRowFunctorVTable[];   // 0x000000014163BE20

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60

// The names of a table's records and the map from name to record.
struct Map_140063F50 { unsigned long long nBuckets; void* ppBuckets; };
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct LinkTable_14021D020
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    Map_140063F50 tMap;                     // 0x18
};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct Table_0000000140761F90;
Table_0000000140761F90* sub_0000000140761F90();   // 0x0000000140761F90
extern IAllocator_415AEB00 g_0000000141C1BEE0;   // 0x0000000141C1BEE0
// iblis: differs reviewed explicit allocator vtable view.

struct D2DataTables
{
    char unk0x0[0x4F8];
    LinkTable_14021D020* link_530;        // 0x530
    D2TxtRowVector tSoundEnviron;           // 0x538
    LinkTable_14021D020* pSoundEnvironLink; // 0x550
};

// 0x0000000140283050
void sub_0000000140283050(D2DataTables* pDataTables)
{
    D2BinFieldStrc pTbl[] =
    {
        { "Handle", 19, 47, 0x00, &pDataTables->pSoundEnvironLink },
        { "Song", 21, 0, 0x34, &pDataTables->link_530 },
        { "Indoors", 4, 0, 0x38, nullptr },
        { "Day Ambience", 21, 0, 0x3C, &pDataTables->link_530 },
        { "Night Ambience", 21, 0, 0x40, &pDataTables->link_530 },
        { "Day Event", 21, 0, 0x44, &pDataTables->link_530 },
        { "Night Event", 21, 0, 0x48, &pDataTables->link_530 },
        { "Event Delay", 2, 0, 0x4C, nullptr },
        { "Material 1", 2, 0, 0x50, nullptr },
        { "Material 2", 2, 0, 0x54, nullptr },
        { "HD Day Ambience", 21, 0, 0x58, &pDataTables->link_530 },
        { "HD Night Ambience", 21, 0, 0x5C, &pDataTables->link_530 },
        { "HD Day Event", 21, 0, 0x60, &pDataTables->link_530 },
        { "HD Night Event", 21, 0, 0x64, &pDataTables->link_530 },
        { "HD Event Delay", 2, 0, 0x68, nullptr },
        { "HD Material 1", 2, 0, 0x6C, nullptr },
        { "HD Material 2", 2, 0, 0x70, nullptr },
        { "SFX EAX Environ", 2, 0, 0x74, nullptr },
        { "SFX EAX Room Vol", 2, 0, 0x78, nullptr },
        { "SFX EAX Room HF", 2, 0, 0x7C, nullptr },
        { "SFX EAX Decay Time", 2, 0, 0x80, nullptr },
        { "SFX EAX Decay HF", 2, 0, 0x84, nullptr },
        { "SFX EAX Reflect", 2, 0, 0x88, nullptr },
        { "SFX EAX Reflect Delay", 2, 0, 0x8C, nullptr },
        { "SFX EAX Reverb", 2, 0, 0x90, nullptr },
        { "SFX EAX Rev Delay", 2, 0, 0x94, nullptr },
        { "VOX EAX Environ", 2, 0, 0x98, nullptr },
        { "VOX EAX Room Vol", 2, 0, 0x9C, nullptr },
        { "VOX EAX Room HF", 2, 0, 0xA0, nullptr },
        { "VOX EAX Decay Time", 2, 0, 0xA4, nullptr },
        { "VOX EAX Decay HF", 2, 0, 0xA8, nullptr },
        { "VOX EAX Reflect", 2, 0, 0xAC, nullptr },
        { "VOX EAX Reflect Delay", 2, 0, 0xB0, nullptr },
        { "VOX EAX Reverb", 2, 0, 0xB4, nullptr },
        { "VOX EAX Rev Delay", 2, 0, 0xB8, nullptr },
        { "InheritEnvrionment", 2, 0, 0xBC, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    pDataTables->tSoundEnviron.nSize = 0;
    if (LinkTable_14021D020* pLinkTable = pDataTables->pSoundEnvironLink)
    {
        sub_000000014075F1C0();
        sub_0000000140063F50(&pLinkTable->tMap);
        if (pLinkTable->nCapacity >= 0)
        {
            void* pMemory = pLinkTable->pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, pMemory);
            pLinkTable->pData = nullptr;
        }
        g_0000000141C1BEE0.pVtbl->pfFree(&g_0000000141C1BEE0, pLinkTable);
    }
    pDataTables->pSoundEnvironLink = reinterpret_cast<LinkTable_14021D020*>(sub_0000000140761F90());

    D2TxtRowVector tRows;
    D2TxtRowCallback tCallback(gpSoundEnvironRowFunctorVTable, &tRows);
    DATATBLS_CompileTxt(3, "soundenviron", "soundenviron", "soundenviron", pTbl, 0xC0, &tCallback);

    D2TxtRowVector tResult;
    D2TxtRowVector_MoveFrom((Array_140220B40*)&tResult, (Array_140220B40*)&tRows);
    if (!(tRows.nCapacity & 0x8000000000000000))
    {
        void* pMemory = tRows.pData;
        IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
        pAllocator->pVtbl->pfFree(pAllocator, pMemory);
        tRows.pData = nullptr;
    }

    D2TxtRowVector* pTarget = &pDataTables->tSoundEnviron;
    if (pTarget != &tResult)
    {
        if (pTarget->nCapacity >= 0)
        {
            void* pMemory = pTarget->pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, pMemory);
            pTarget->pData = nullptr;
        }
        D2TxtRowVector_MoveFrom((Array_140220B40*)pTarget, (Array_140220B40*)&tResult);
    }

    if (!(tResult.nCapacity & 0x8000000000000000))
    {
        IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
        pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
    }
}
