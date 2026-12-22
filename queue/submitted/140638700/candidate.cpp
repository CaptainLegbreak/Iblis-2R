// Removes the element at an index by moving the last element into its place and dropping the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Vector_1406393A0
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10, top bit set when the buffer is not owned
};
void sub_0000000140639430(Vector_1406393A0* pDst, Vector_1406393A0* pSrc);   // 0x0000000140639430

struct Record_1406393A0;
Record_1406393A0* sub_00000001406393A0(Record_1406393A0* pDst, Record_1406393A0* pSrc);   // 0x00000001406393A0

struct Item_140638700
{
    unsigned int aWords[41];
};

struct Entry_140638700
{
    unsigned char nType;                    // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    Vector_1406393A0 tList;                 // 0x18
    Item_140638700 aInline[8];              // 0x30

    Entry_140638700(Entry_140638700&& t) : nType(t.nType), f04(t.f04), f08(t.f08), n0C(t.n0C), n10(t.n10)
    {
        tList.pData = aInline;
        tList.nCapacity = (long long)0x8000000000000008;
        tList.nSize = 0;
        sub_0000000140639430(&tList, &t.tList);
    }
    ~Entry_140638700()
    {
        if (tList.nCapacity >= 0)
        {
            void* pData = tList.pData;
            sub_0000000140BB4BD0()->Free(pData);
            tList.pData = nullptr;
        }
    }
};

struct Owner_140638700
{
    char unk0x00[0x38];
    Entry_140638700* pBegin;                // 0x38
    Entry_140638700* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140638700
void Owner_140638700::RemoveAt(unsigned long long nIndex)
{
    Entry_140638700 tLast(static_cast<Entry_140638700&&>(pEnd[-1]));
    sub_00000001406393A0((Record_1406393A0*)&pBegin[nIndex], (Record_1406393A0*)&tLast);
    pEnd[-1].~Entry_140638700();
    --pEnd;
}
