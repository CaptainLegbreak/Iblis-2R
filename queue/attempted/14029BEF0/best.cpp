typedef unsigned char uint8_t;

struct Record_14029BEF0
{
    char unk0x00[0x44];
    bool bUsed;                             // 0x44
    char unk0x45[0x4A - 0x45];
    short aTypes[6];                        // 0x4A
    char unk0x56[0xE8 - 0x56];
};

struct ItemTypeRecord
{
    char unk0x00[0xE4];
    uint8_t aPages[2];                      // 0xE4
    char unk0xE6[2];
};

struct Page_14029BEF0
{
    unsigned short nId;                     // 0x00
    char unk0x02[6];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1340];
    Page_14029BEF0* pPages;                 // 0x1340
    unsigned long long nPages;              // 0x1348
    char unk0x1350[0x1880 - 0x1350];
    Record_14029BEF0* pRecords;             // 0x1880
    unsigned long long nRecords;            // 0x1888
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

template <class T>
struct PointerArray
{
    T** data;                               // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity : 63;       // 0x10
    unsigned long long notOwned : 1;

    __forceinline T** begin() const { return data; }
    __forceinline T** end() const { return data + size; }
};
extern PointerArray<Record_14029BEF0> g_0000000141D262A0;   // 0x0000000141D262A0
// iblis: differs its other units each see one array and call it g_array; this one uses both arrays, so it needs two names
extern PointerArray<Page_14029BEF0> g_0000000141D262B8;   // 0x0000000141D262B8
// iblis: differs its other units each see one array and call it g_array; this one uses both arrays, so it needs two names
extern long long g_0000000141C81478;   // 0x0000000141C81478
extern long long g_0000000141C81488;   // 0x0000000141C81488
extern long long g_0000000141C81480;   // 0x0000000141C81480

int sub_000000014029C5C0();   // 0x000000014029C5C0
int sub_000000014029C130();   // 0x000000014029C130
void sub_000000014029D500(void* self, unsigned long long required);   // 0x000000014029D500
void sub_000000014029D300(void* self, unsigned long long required);   // 0x000000014029D300
ItemTypeRecord* sub_0000000140226B90(uint8_t nVersion, int nId);   // 0x0000000140226B90

__forceinline bool HasPage(const Record_14029BEF0* pRecord, uint8_t nId)
{
    for (const short* p = pRecord->aTypes, *pEnd = pRecord->aTypes + 6; p != pEnd; ++p)
    {
        const ItemTypeRecord* pType = sub_0000000140226B90(3, *p);
        if (pType)
            for (long long k = 0; k < 2; ++k)
                if (pType->aPages[k] == nId)
                    return true;
    }
    return false;
}

__forceinline bool AnyHasPage(Record_14029BEF0** pp, Record_14029BEF0** ppEnd, uint8_t nId)
{
    for (Record_14029BEF0** p = pp; p != ppEnd; ++p)
        if (HasPage(*p, static_cast<unsigned short>(nId)))
            return true;
    return false;
}

// The end is read before the start, as the original does.
struct Range_14029BEF0
{
    Record_14029BEF0** pEnd;
    Record_14029BEF0** pBegin;
};

__forceinline Range_14029BEF0 MakeRange(Record_14029BEF0** pEnd, Record_14029BEF0** pBegin)
{
    Range_14029BEF0 t;
    t.pEnd = pEnd;
    t.pBegin = pBegin;
    return t;
}

// Collects the used records of the third data version, then the pages that one of those records' item types is on.
// 0x000000014029BEF0
void sub_000000014029BEF0()
{
    g_0000000141C81480 = sub_000000014029C5C0();
    {
        const long long nCount = sub_000000014029C130();
        D2DataTablesStrc* pTables = g_aDataTables[3].pDataTables;
        g_0000000141D262A0.size = 0;
        g_0000000141C81478 = nCount;
        sub_000000014029D500(reinterpret_cast<void*>(g_0000000141C81478), pTables->nRecords);
        for (int i = 0; i < pTables->nRecords; ++i)
        {
            if (pTables->pRecords[i].bUsed)
            {
                Record_14029BEF0* pRecord = &pTables->pRecords[i];
                if (g_0000000141D262A0.size == g_0000000141D262A0.capacity)
                    sub_000000014029D500(&g_0000000141D262A0, g_0000000141D262A0.capacity + 1);
                g_0000000141D262A0.data[g_0000000141D262A0.size] = pRecord;
                ++g_0000000141D262A0.size;
            }
        }
    }
    {
        D2DataTablesStrc* pTables = g_aDataTables[3].pDataTables;
        g_0000000141D262B8.size = 0;
        sub_000000014029D300(&g_0000000141D262B8, pTables->nPages);
        for (int i = 0; i < pTables->nPages; ++i)
        {
            const auto tRecords = MakeRange(g_0000000141D262A0.end(), g_0000000141D262A0.begin());
            struct { unsigned short v; } tPage;
            tPage.v = pTables->pPages[i].nId;
            if (AnyHasPage(tRecords.pBegin, tRecords.pEnd, tPage.v))
            {
                Page_14029BEF0* pPage = &pTables->pPages[i];
                if (g_0000000141D262B8.size == g_0000000141D262B8.capacity)
                    sub_000000014029D300(&g_0000000141D262B8, g_0000000141D262B8.capacity + 1);
                g_0000000141D262B8.data[g_0000000141D262B8.size] = pPage;
                ++g_0000000141D262B8.size;
            }
        }
    }
    g_0000000141C81488 = static_cast<int>(g_0000000141D262A0.size);
}
