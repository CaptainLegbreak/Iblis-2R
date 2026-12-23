struct Pair_1407D2F30
{
    unsigned int nKey;
    int nValue;
};

struct Table_1407D2F30
{
    Pair_1407D2F30* pEntries;
    unsigned long long nCount;
};
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30

struct Table_140350;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) int sub_0000000140140350(Table_140350* p, const unsigned int* key);   // 0x0000000140140350

struct DataTables_1400AB780
{
    char gap000[0x258];
    Table_1407D2F30* pKnownIds;     // 0x258
};
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
// iblis: differs the same global, seen through the types this unit names

// An insert's result: the iterator to the element and whether it was added.
struct InsertResult_140D25980
{
    void* aIterator[3];
    bool bInserted;
};

// A set of unsigned ids (a blz hash set).
struct IdSet_140D25980
{
    char aData[0x68];

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) InsertResult_140D25980 Insert(const unsigned int& nKey);   // 0x0000000140097B70
};

struct Lists_140D25980
{
    char gap00[0x78];
    IdSet_140D25980 tFirst;         // 0x78
    IdSet_140D25980 tSecond;        // 0xE0
};

struct Kind_140D25980
{
    char gap0[8];
    bool bFirst;                    // 0x08
};

struct Source_140D25980
{
    char gap00[0x80];
    unsigned int nId;               // 0x80
};

struct Tracker_140D25980
{
    char gap00[0x10];
    Kind_140D25980* pKind;          // 0x10
    char gap18[0x20];
    Lists_140D25980* pLists;        // 0x38
    Source_140D25980* pSource;      // 0x40

    void sub_0000000140D25980(bool bAdd);
};

// Adds the source's id to the first or second list (by the kind's flag), when it is a known id, or removes it.
// 0x0000000140D25980
void Tracker_140D25980::sub_0000000140D25980(bool bAdd)
{
    Lists_140D25980* pTarget = pLists;
    if (!pTarget || !pKind || !pSource)
        return;
    unsigned int nId = pSource->nId;
    bool bFirst = pKind->bFirst;
    if (bAdd)
    {
        if (bFirst)
        {
            if (sub_00000001407D2F30(g_0000000141E14C70->pKnownIds, nId) == -1)
                return;
            pTarget->tFirst.Insert(nId);
        }
        else
        {
            if (sub_00000001407D2F30(g_0000000141E14C70->pKnownIds, nId) == -1)
                return;
            pTarget->tSecond.Insert(nId);
        }
    }
    else
    {
        sub_0000000140140350(reinterpret_cast<Table_140350*>(bFirst ? &pTarget->tFirst : &pTarget->tSecond), &nId);
    }
}
