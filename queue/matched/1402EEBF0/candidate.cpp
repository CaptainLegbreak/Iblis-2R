struct Row
{
    int nKey;                               // 0x00
    int nId;                                // 0x04
    int nCoordinate;                        // 0x08
    unsigned char bCancelled;               // 0x0C
    char aUnknown0D[3];
    void* aValue[0x700 / 8];                // 0x10
};
struct Array
{
    Row* pData;                         // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity;            // 0x10

    Row* begin() { return pData; }
    Row& operator[](unsigned long long i) { return pData[i]; }
};
struct SmallRow_1402EEBF0
{
    int nKey;                               // 0x00
    int nUnknown04;                         // 0x04
    int nUnknown08;                         // 0x08
    unsigned char bCancelled;               // 0x0C
};
struct SmallRows_1402EEBF0
{
    SmallRow_1402EEBF0* pData;                    // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    SmallRow_1402EEBF0& operator[](unsigned long long i) { return pData[i]; }
};
// The object whose watches the callee drops.
struct Owner
{
    char aUnknown0000[0x5820];
    SmallRows_1402EEBF0 tSmall;                   // 0x5820
    char aUnknown5838[0x5BA8 - 0x5838];
    Array tRows;                         // 0x5BA8

    bool Remove(int nPlayer);               // 0x00000001402EE5F0
};
Row* sub_00000001402EED40(Array* pRows, Row* pWhere);   // 0x00000001402EED40
void sub_00000001402EEB30(Owner* owner);   // 0x00000001402EEB30

// Removes the cancelled rows of both tables, last first.
// 0x00000001402EEBF0
void sub_00000001402EEBF0(Owner* pOwner)
{
    Array& tRows = pOwner->tRows;
    for (int i = (int)tRows.size - 1; i >= 0; --i)
    {
        if (tRows[i].bCancelled == 1)
            sub_00000001402EED40(&tRows, tRows.begin() + i);
    }
    SmallRows_1402EEBF0& tSmall = pOwner->tSmall;
    for (long long i = (int)tSmall.nCount - 1; i >= 0; --i)
    {
        if (tSmall[i].bCancelled == 1)
            pOwner->Remove(tSmall[i].nKey);
    }
    sub_00000001402EEB30(pOwner);
}
