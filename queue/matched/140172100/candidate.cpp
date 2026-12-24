struct String_1400357E0;
String_1400357E0* sub_0000000140172BD0(String_1400357E0* pTo, String_1400357E0* pFrom);   // 0x0000000140172BD0
struct Record_1401729C0;
Record_1401729C0* sub_00000001401729C0(Record_1401729C0* pThis, Record_1401729C0* pRight);   // 0x00000001401729C0
struct Object_140172910;
void sub_0000000140172910(Object_140172910* pThis);   // 0x0000000140172910

// A shared pointer: the object and its control block.
struct Shared_140172100
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08
};

// One block of 0x48 bytes, moved by 0x140172BD0.
struct Inner_140172100
{
    long long a[9];
};

// The 0x110-byte record of 0x1401729C0 and 0x140172910.
struct Record_140172100
{
    Shared_140172100 tHead;                 // 0x00
    int n10;                                // 0x10
    long long n18;                          // 0x18
    int n20;                                // 0x20
    Inner_140172100 tFirst;                 // 0x28
    Inner_140172100 tSecond;                // 0x70
    Inner_140172100 tThird;                 // 0xB8
    float fX;                               // 0x100
    float fY;                               // 0x104
    char b108;                              // 0x108

    Record_140172100(Record_140172100& other)
    {
        tHead.pObject = other.tHead.pObject;
        tHead.pControl = other.tHead.pControl;
        other.tHead.pObject = nullptr;
        other.tHead.pControl = nullptr;
        n10 = other.n10;
        n18 = other.n18;
        n20 = other.n20;
        sub_0000000140172BD0((String_1400357E0*)&tFirst, (String_1400357E0*)&other.tFirst);
        sub_0000000140172BD0((String_1400357E0*)&tSecond, (String_1400357E0*)&other.tSecond);
        sub_0000000140172BD0((String_1400357E0*)&tThird, (String_1400357E0*)&other.tThird);
        fX = other.fX;
        fY = other.fY;
        b108 = other.b108;
    }
    ~Record_140172100()
    {
        sub_0000000140172910((Object_140172910*)this);
    }
};

struct Owner_140172100
{
    char pad00[0x38];
    Record_140172100* pFirst;               // 0x38
    Record_140172100* pLast;                // 0x40

    void sub_0000000140172100(unsigned long long nIndex);
};

// Removes the record at the index by moving the last record into its place.
// 0x0000000140172100
void Owner_140172100::sub_0000000140172100(unsigned long long nIndex)
{
    Record_140172100 tLast(pLast[-1]);
    sub_00000001401729C0((Record_1401729C0*)&pFirst[nIndex], (Record_1401729C0*)&tLast);
    pLast[-1].~Record_140172100();
    --pLast;
}
