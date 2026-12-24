// Removes the element at an index by moving the last element into its place and dropping the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1405C9AC0
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10, top bit set when the buffer is not owned
};
void sub_00000001405C9AC0(Array_1405C9AC0* pThis, Array_1405C9AC0* pOther);   // 0x00000001405C9AC0

struct Record_1405C9A30;
Record_1405C9A30* sub_00000001405C9A30(Record_1405C9A30* pDst, Record_1405C9A30* pSrc);   // 0x00000001405C9A30

struct Item_1405C8D90
{
    unsigned int aWords[41];
};

struct Entry_1405C8D90
{
    unsigned char nType;                    // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    Array_1405C9AC0 tList;                 // 0x18
    Item_1405C8D90 aInline[8];              // 0x30

    Entry_1405C8D90(Entry_1405C8D90&& t) : nType(t.nType), f04(t.f04), f08(t.f08), n0C(t.n0C), n10(t.n10)
    {
        tList.pData = aInline;
        tList.nCapacity = (long long)0x8000000000000008;
        tList.nSize = 0;
        sub_00000001405C9AC0(&tList, &t.tList);
    }
    ~Entry_1405C8D90()
    {
        if (tList.nCapacity >= 0)
        {
            void* pData = tList.pData;
            sub_0000000140B3AC60()->Free(pData);
            tList.pData = nullptr;
        }
    }
};

struct Owner_1405C8D90
{
    char unk0x00[0x38];
    Entry_1405C8D90* pBegin;                // 0x38
    Entry_1405C8D90* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x00000001405C8D90
void Owner_1405C8D90::RemoveAt(unsigned long long nIndex)
{
    Entry_1405C8D90 tLast(static_cast<Entry_1405C8D90&&>(pEnd[-1]));
    sub_00000001405C9A30((Record_1405C9A30*)&pBegin[nIndex], (Record_1405C9A30*)&tLast);
    pEnd[-1].~Entry_1405C8D90();
    --pEnd;
}
