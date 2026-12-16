struct SmallVector_1402670A0;
struct SmallVector_1402C8380;
void sub_00000001402670A0(SmallVector_1402670A0* pThis, const SmallVector_1402670A0* pOther);   // 0x00000001402670A0
void sub_00000001402C8380(SmallVector_1402C8380* pThis, const SmallVector_1402C8380* pOther);   // 0x00000001402C8380

struct SmallVector_1402670A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x28];                     // 0x18

    SmallVector_1402670A0(const SmallVector_1402670A0& tOther)
        : pData(aInline), nSize(0), nCapacity(0x8000000000000003)
    {
        sub_00000001402670A0(this, &tOther);
    }
};

struct SmallVector_1402C8380
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x40];                     // 0x18

    SmallVector_1402C8380(const SmallVector_1402C8380& tOther)
        : pData(aInline), nSize(0), nCapacity(0x8000000000000008)
    {
        sub_00000001402C8380(this, &tOther);
    }
};

struct Record_1402C8100
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    SmallVector_1402670A0 tFirst;           // 0x18
    SmallVector_1402C8380 tSecond;          // 0x58

    Record_1402C8100(const Record_1402C8100& tOther);
};

// 0x00000001402C8100
Record_1402C8100::Record_1402C8100(const Record_1402C8100& tOther)
    : n00(tOther.n00), n04(tOther.n04), n08(tOther.n08), n0C(tOther.n0C), n10(tOther.n10), n14(tOther.n14),
      tFirst(tOther.tFirst), tSecond(tOther.tSecond)
{
}
