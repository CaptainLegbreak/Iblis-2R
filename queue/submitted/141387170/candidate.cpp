// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510

// A table whose storage is stolen on move.
struct Table_141387170
{
    void* pHeader;                          // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    int nValue;                             // 0x18

    void Steal(Table_141387170& tFrom)
    {
        pHeader = tFrom.pHeader;
        nValue = tFrom.nValue;
        pSecond = tFrom.pSecond;
        pFirst = tFrom.pFirst;
        tFrom.pSecond = nullptr;
        tFrom.pFirst = nullptr;
    }
};

struct Object_141387170
{
    int nId;                                // 0x00
    char pad04[0x04];
    char tPayload[0x28];                    // 0x08
    Table_141387170 tFirst;                 // 0x30
    unsigned short nFlags;                  // 0x50
    char pad52[0x06];
    Table_141387170 tSecond;                // 0x58
};

// Move-assigns the object: the id, the payload, then steals both tables.
// 0x0000000141387170
Object_141387170* sub_0000000141387170(Object_141387170* pThis, Object_141387170* pFrom)
{
    pThis->nId = pFrom->nId;
    ((String_140088E90*)(pThis->tPayload))->MoveFrom(*(String_140088E90*)(pFrom->tPayload));
    Member_140079D20((D2BucketTable*)&pThis->tFirst);
    pThis->tFirst.Steal(pFrom->tFirst);
    pThis->nFlags = pFrom->nFlags;
    sub_0000000140095510((Map_140095510*)&pThis->tSecond);
    pThis->tSecond.Steal(pFrom->tSecond);
    return pThis;
}
