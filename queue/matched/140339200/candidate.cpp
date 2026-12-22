struct Row
{
    int nKey;                               // 0x00
    int nId;                                // 0x04
    int nCoordinate;                        // 0x08
    unsigned char bCancelled;               // 0x0C
    char aUnknown0D[3];
    void* aValue[0x780 / 8];                // 0x10
};
struct Array
{
    Row* pData;                         // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity;            // 0x10

    Row* begin() { return pData; }
    Row& operator[](unsigned long long i) { return pData[i]; }
};
struct SmallRow_140339200
{
    int nKey;                               // 0x00
    int nUnknown04;                         // 0x04
    int nUnknown08;                         // 0x08
    unsigned char bCancelled;               // 0x0C
};
struct SmallRows_140339200
{
    SmallRow_140339200* pData;                    // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    SmallRow_140339200& operator[](unsigned long long i) { return pData[i]; }
};
// The object whose watches the callee drops.
struct Manager_140338B60
{
    char aUnknown0000[0x5820];
    SmallRows_140339200 tSmall;                   // 0x5820
    char aUnknown5838[0x5BA8 - 0x5838];
    Array tRows;                         // 0x5BA8

    bool Remove(int nPlayer);               // 0x0000000140338B60
};
Row* sub_00000001403392D0(Array* pRows, Row* pWhere);   // 0x00000001403392D0
void sub_0000000140339140(Manager_140338B60* pOwner);   // 0x0000000140339140

// Removes the cancelled rows of both tables, last first.
// 0x0000000140339200
void sub_0000000140339200(Manager_140338B60* pOwner)
{
    Array& tRows = pOwner->tRows;
    for (int i = (int)tRows.size - 1; i >= 0; --i)
    {
        if (tRows[i].bCancelled == 1)
            sub_00000001403392D0(&tRows, tRows.begin() + i);
    }
    SmallRows_140339200& tSmall = pOwner->tSmall;
    for (long long i = (int)tSmall.nCount - 1; i >= 0; --i)
    {
        if (tSmall[i].bCancelled == 1)
            pOwner->Remove(tSmall[i].nKey);
    }
    sub_0000000140339140(pOwner);
}


