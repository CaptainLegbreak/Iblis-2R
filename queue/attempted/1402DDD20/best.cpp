typedef unsigned char uint8_t;

struct Record_1402DDD20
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

struct Page_1402DDD20
{
    unsigned short nId;                     // 0x00
    char unk0x02[6];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1340];
    Page_1402DDD20* pPages;                 // 0x1340
    unsigned long long nPages;              // 0x1348
    char unk0x1350[0x1880 - 0x1350];
    Record_1402DDD20* pRecords;             // 0x1880
    unsigned long long nRecords;            // 0x1888
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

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
extern PointerArray<Record_1402DDD20> g_0000000141E15520;   // 0x0000000141E15520
// iblis: differs its other units each see one array and call it g_array; this one uses both arrays, so it needs two names
extern PointerArray<Page_1402DDD20> g_0000000141E15538;   // 0x0000000141E15538
// iblis: differs its other units each see one array and call it g_array; this one uses both arrays, so it needs two names
extern long long g_0000000141D70688;   // 0x0000000141D70688
extern long long g_0000000141D70690;   // 0x0000000141D70690
extern long long g_0000000141D70698;   // 0x0000000141D70698

int sub_00000001402DE3F0();   // 0x00000001402DE3F0
int sub_00000001402DDF60();   // 0x00000001402DDF60
void sub_00000001402DF2D0(void* self, unsigned long long required);   // 0x00000001402DF2D0
void sub_00000001402DF0D0(void* self, unsigned long long required);   // 0x00000001402DF0D0
ItemTypeRecord* sub_000000014026DAD0(uint8_t nVersion, int nId);   // 0x000000014026DAD0

__forceinline bool HasPage(const Record_1402DDD20* pRecord, uint8_t nId)
{
    for (const short* p = pRecord->aTypes, *pEnd = pRecord->aTypes + 6; p != pEnd; ++p)
    {
        const ItemTypeRecord* pType = sub_000000014026DAD0(3, *p);
        if (pType)
            for (long long k = 0; k < 2; ++k)
                if (pType->aPages[k] == nId)
                    return true;
    }
    return false;
}

__forceinline bool AnyHasPage(Record_1402DDD20** pp, Record_1402DDD20** ppEnd, uint8_t nId)
{
    for (Record_1402DDD20** p = pp; p != ppEnd; ++p)
        if (HasPage(*p, static_cast<unsigned short>(nId)))
            return true;
    return false;
}

// The end is read before the start, as the original does.
struct Range_1402DDD20
{
    Record_1402DDD20** pEnd;
    Record_1402DDD20** pBegin;
};

__forceinline Range_1402DDD20 MakeRange(Record_1402DDD20** pEnd, Record_1402DDD20** pBegin)
{
    Range_1402DDD20 t;
    t.pEnd = pEnd;
    t.pBegin = pBegin;
    return t;
}

// Collects the used records of the third data version, then the pages that one of those records' item types is on.
// 0x00000001402DDD20
void sub_00000001402DDD20()
{
    g_0000000141D70698 = sub_00000001402DE3F0();
    {
        const long long nCount = sub_00000001402DDF60();
        D2DataTablesStrc* pTables = g_aDataTables[3].pDataTables;
        g_0000000141E15520.size = 0;
        g_0000000141D70688 = nCount;
        sub_00000001402DF2D0(reinterpret_cast<void*>(g_0000000141D70688), pTables->nRecords);
        for (int i = 0; i < pTables->nRecords; ++i)
        {
            if (pTables->pRecords[i].bUsed)
            {
                Record_1402DDD20* pRecord = &pTables->pRecords[i];
                if (g_0000000141E15520.size == g_0000000141E15520.capacity)
                    sub_00000001402DF2D0(&g_0000000141E15520, g_0000000141E15520.capacity + 1);
                g_0000000141E15520.data[g_0000000141E15520.size] = pRecord;
                ++g_0000000141E15520.size;
            }
        }
    }
    {
        D2DataTablesStrc* pTables = g_aDataTables[3].pDataTables;
        g_0000000141E15538.size = 0;
        sub_00000001402DF0D0(&g_0000000141E15538, pTables->nPages);
        for (int i = 0; i < pTables->nPages; ++i)
        {
            const auto tRecords = MakeRange(g_0000000141E15520.end(), g_0000000141E15520.begin());
            struct { unsigned short v; } tPage;
            tPage.v = pTables->pPages[i].nId;
            if (AnyHasPage(tRecords.pBegin, tRecords.pEnd, tPage.v))
            {
                Page_1402DDD20* pPage = &pTables->pPages[i];
                if (g_0000000141E15538.size == g_0000000141E15538.capacity)
                    sub_00000001402DF0D0(&g_0000000141E15538, g_0000000141E15538.capacity + 1);
                g_0000000141E15538.data[g_0000000141E15538.size] = pPage;
                ++g_0000000141E15538.size;
            }
        }
    }
    g_0000000141D70690 = static_cast<int>(g_0000000141E15520.size);
}
