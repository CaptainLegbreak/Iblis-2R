struct Pair_140761FF0
{
    unsigned int nKey;
    int nValue;
};

struct Table_140761FF0
{
    Pair_140761FF0* pEntries;
    unsigned long long nCount;
};
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0

struct Table_140350;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) int sub_000000014011AF30(Table_140350* p, const unsigned int* key);   // 0x000000014011AF30

struct DataTables_14009AA00
{
    char gap000[0x220];
    Table_140761FF0* pKnownIds;     // 0x258
};
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0

// An insert's result: the iterator to the element and whether it was added.
struct InsertResult_140CA2D70
{
    void* aIterator[3];
    bool bInserted;
};

// A set of unsigned ids (a blz hash set).
struct IdSet_140CA2D70
{
    char aData[0x68];

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) InsertResult_140CA2D70 Insert(const unsigned int& nKey);   // 0x0000000140087520
};

struct Lists_140CA2D70
{
    char gap00[0x78];
    IdSet_140CA2D70 tFirst;         // 0x78
    IdSet_140CA2D70 tSecond;        // 0xE0
};

struct Kind_140CA2D70
{
    char gap0[8];
    bool bFirst;                    // 0x08
};

struct Source_140CA2D70
{
    char gap00[0x80];
    unsigned int nId;               // 0x80
};

struct Tracker_140CA2D70
{
    char gap00[0x10];
    Kind_140CA2D70* pKind;          // 0x10
    char gap18[0x20];
    Lists_140CA2D70* pLists;        // 0x38
    Source_140CA2D70* pSource;      // 0x40

    void sub_0000000140CA2D70(bool bAdd);
};

// Adds the source's id to the first or second list (by the kind's flag), when it is a known id, or removes it.
// 0x0000000140CA2D70
void Tracker_140CA2D70::sub_0000000140CA2D70(bool bAdd)
{
    Lists_140CA2D70* pTarget = pLists;
    if (!pTarget || !pKind || !pSource)
        return;
    unsigned int nId = pSource->nId;
    bool bFirst = pKind->bFirst;
    if (bAdd)
    {
        if (bFirst)
        {
            if (sub_0000000140761FF0(g_0000000141D259F0->pKnownIds, nId) == -1)
                return;
            pTarget->tFirst.Insert(nId);
        }
        else
        {
            if (sub_0000000140761FF0(g_0000000141D259F0->pKnownIds, nId) == -1)
                return;
            pTarget->tSecond.Insert(nId);
        }
    }
    else
    {
        sub_000000014011AF30(reinterpret_cast<Table_140350*>(bFirst ? &pTarget->tFirst : &pTarget->tSecond), &nId);
    }
}
