struct V3 { float x, y, z; };

V3 sub_0000000141022680();   // 0x0000000141022680
// iblis: differs declared returning the default vector by value: the same call, with the result slot passed in rcx and returned
extern int g_0000000141D38140;   // 0x0000000141D38140

// One element stream of a group: its data, whether it is set, and the element count of its format (1 to 11).
struct Stream_141031F50
{
    char* pData;                            // 0x00
    int nSet;                               // 0x08
    unsigned int nFormat;                   // 0x0C
    void* p10;                              // 0x10
};

struct Group_141031F50
{
    char aPad00[0x28];
    Stream_141031F50* pStreams;             // 0x28
};

struct Groups_141031F50
{
    char aPad00[0x38];
    Group_141031F50** ppGroups;             // 0x38
};

// Where an id's data sits: the group index (high 16 bits) and the stride (low 16 bits), in pages of 128.
struct Slot_141031F50
{
    unsigned int n00;                       // 0x00
    unsigned int nPacked;                   // 0x04
};

struct Index_141031F50
{
    char aPad00[0x28];
    Slot_141031F50** ppPages;               // 0x28
};

inline V3 Lookup(unsigned int nStream, Index_141031F50* pIndex, unsigned int nId, Groups_141031F50* pGroups)
{
    unsigned int nInvalid = g_0000000141D38140;
    if (nId == nInvalid)
        return sub_0000000141022680();
    unsigned int nPacked = pIndex->ppPages[nId >> 7][nId & 0x7F].nPacked;
    unsigned int nStride = nPacked & 0xFFFF;
    unsigned int nGroup = nPacked >> 16;
    char* pData = nullptr;
    unsigned int nIndex = 0;
    if (nStream != nInvalid)
    {
        Stream_141031F50* pStream = &pGroups->ppGroups[nGroup]->pStreams[nStream];
        if (pStream->pData && pStream->nFormat - 1 <= 10 && pStream->nSet)
        {
            pData = pStream->pData;
            nIndex = pStream->nFormat;
        }
    }
    return *(V3*)(pData + nIndex * nStride);
}

// Reads the vector for nId from stream nStream into pResult; an id equal to the invalid id gives the default vector.
// 0x0000000141031F50
void sub_0000000141031F50(unsigned int nStream, Index_141031F50* pIndex, unsigned int nId, Groups_141031F50* pGroups, V3* pResult)
{
    *pResult = Lookup(nStream, pIndex, nId, pGroups);
}
