struct String_140035890;
String_140035890* sub_00000001401B0520(String_140035890* pTo, String_140035890* pFrom);   // 0x00000001401B0520
struct Record_1401B0310;
Record_1401B0310* sub_00000001401B0310(Record_1401B0310* pThis, Record_1401B0310* pRight);   // 0x00000001401B0310
struct Object_1401B0260;
void sub_00000001401B0260(Object_1401B0260* pThis);   // 0x00000001401B0260

// A shared pointer: the object and its control block.
struct Shared_1401AFA50
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08
};

// One block of 0x48 bytes, moved by 0x1401B0520.
struct Inner_1401AFA50
{
    long long a[9];
};

// The 0x110-byte record of 0x1401B0310 and 0x1401B0260.
struct Record_1401AFA50
{
    Shared_1401AFA50 tHead;                 // 0x00
    int n10;                                // 0x10
    long long n18;                          // 0x18
    int n20;                                // 0x20
    Inner_1401AFA50 tFirst;                 // 0x28
    Inner_1401AFA50 tSecond;                // 0x70
    Inner_1401AFA50 tThird;                 // 0xB8
    float fX;                               // 0x100
    float fY;                               // 0x104
    char b108;                              // 0x108

    Record_1401AFA50(Record_1401AFA50& other)
    {
        tHead.pObject = other.tHead.pObject;
        tHead.pControl = other.tHead.pControl;
        other.tHead.pObject = nullptr;
        other.tHead.pControl = nullptr;
        n10 = other.n10;
        n18 = other.n18;
        n20 = other.n20;
        sub_00000001401B0520((String_140035890*)&tFirst, (String_140035890*)&other.tFirst);
        sub_00000001401B0520((String_140035890*)&tSecond, (String_140035890*)&other.tSecond);
        sub_00000001401B0520((String_140035890*)&tThird, (String_140035890*)&other.tThird);
        fX = other.fX;
        fY = other.fY;
        b108 = other.b108;
    }
    ~Record_1401AFA50()
    {
        sub_00000001401B0260((Object_1401B0260*)this);
    }
};

struct Owner_1401AFA50
{
    char pad00[0x38];
    Record_1401AFA50* pFirst;               // 0x38
    Record_1401AFA50* pLast;                // 0x40

    void sub_00000001401AFA50(unsigned long long nIndex);
};

// Removes the record at the index by moving the last record into its place.
// 0x00000001401AFA50
void Owner_1401AFA50::sub_00000001401AFA50(unsigned long long nIndex)
{
    Record_1401AFA50 tLast(pLast[-1]);
    sub_00000001401B0310((Record_1401B0310*)&pFirst[nIndex], (Record_1401B0310*)&tLast);
    pLast[-1].~Record_1401AFA50();
    --pLast;
}
