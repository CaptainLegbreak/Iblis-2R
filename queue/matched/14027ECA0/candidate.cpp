struct Array_1402201C0;
struct Array_14027EEE0;
void sub_00000001402201C0(Array_1402201C0* pThis, Array_1402201C0* pOther);   // 0x00000001402201C0
void sub_000000014027EEE0(Array_14027EEE0* pThis, Array_14027EEE0* pOther);   // 0x000000014027EEE0

struct Array_1402201C0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x28];                     // 0x18

    Array_1402201C0(const Array_1402201C0& tOther)
        : pData(aInline), nSize(0), nCapacity(0x8000000000000003)
    {
        sub_00000001402201C0(this, (Array_1402201C0*)&tOther);
    }
};

struct Array_14027EEE0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x40];                     // 0x18

    Array_14027EEE0(const Array_14027EEE0& tOther)
        : pData(aInline), nSize(0), nCapacity(0x8000000000000008)
    {
        sub_000000014027EEE0(this, (Array_14027EEE0*)&tOther);
    }
};

struct Record_14027ECA0
{
    int n00;                                // 0x00
    int n01;                                // 0x04
    int n04;                                // 0x08
    int n08;                                // 0x0C
    int n0C;                                // 0x10
    int n10;                                // 0x14
    int n14;                                // 0x18
    Array_1402201C0 tFirst;           // 0x1C
    Array_14027EEE0 tSecond;          // 0x5C

    Record_14027ECA0(const Record_14027ECA0& tOther);
};

// 0x000000014027ECA0
Record_14027ECA0::Record_14027ECA0(const Record_14027ECA0& tOther)
    : n00(tOther.n00), n01(tOther.n01), n04(tOther.n04), n08(tOther.n08), n0C(tOther.n0C), n10(tOther.n10), n14(tOther.n14),
      tFirst(tOther.tFirst), tSecond(tOther.tSecond)
{
}
