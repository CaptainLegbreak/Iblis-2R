// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00

// A table whose storage is stolen on move.
struct Table_1412F84F0
{
    void* pHeader;                          // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    int nValue;                             // 0x18

    void Steal(Table_1412F84F0& tFrom)
    {
        pHeader = tFrom.pHeader;
        nValue = tFrom.nValue;
        pSecond = tFrom.pSecond;
        pFirst = tFrom.pFirst;
        tFrom.pSecond = nullptr;
        tFrom.pFirst = nullptr;
    }
};

struct Object_1412F84F0
{
    int nId;                                // 0x00
    char pad04[0x04];
    char tPayload[0x28];                    // 0x08
    Table_1412F84F0 tFirst;                 // 0x30
    unsigned short nFlags;                  // 0x50
    char pad52[0x06];
    Table_1412F84F0 tSecond;                // 0x58
};

// Move-assigns the object: the id, the payload, then steals both tables.
// 0x00000001412F84F0
Object_1412F84F0* sub_00000001412F84F0(Object_1412F84F0* pThis, Object_1412F84F0* pFrom)
{
    pThis->nId = pFrom->nId;
    ((String_14007A040*)(pThis->tPayload))->MoveFrom(*(String_14007A040*)(pFrom->tPayload));
    Member_14006EFD0((D2BucketTable*)&pThis->tFirst);
    pThis->tFirst.Steal(pFrom->tFirst);
    pThis->nFlags = pFrom->nFlags;
    sub_0000000140084B00((Map_140084B00*)&pThis->tSecond);
    pThis->tSecond.Steal(pFrom->tSecond);
    return pThis;
}
