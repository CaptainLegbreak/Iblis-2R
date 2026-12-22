// Copies one record into another: the leading member, the plain fields and the three inner blocks.
struct SharedPtr_140097000;
struct String_140088E90;
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Head_1401B0310
{
    long long a[2];
    Head_1401B0310& operator=(Head_1401B0310& tRight)
    {
        sub_0000000140097000(reinterpret_cast<SharedPtr_140097000*>(this), reinterpret_cast<SharedPtr_140097000*>(&tRight));
        return *this;
    }
};

struct Inner_1401B0310
{
    long long a[9];
    Inner_1401B0310& operator=(Inner_1401B0310& tRight)
    {
        (reinterpret_cast<String_140088E90*>(this))->MoveFrom(*(String_140088E90*)(reinterpret_cast<String_140088E90*>(&tRight)));
        return *this;
    }
};

struct Pair_1401B0310
{
    float fX;
    float fY;
};

struct Record_1401B0310
{
    Head_1401B0310 tHead;         // 0x00
    int n10;                      // 0x10
    long long n18;                // 0x18
    int n20;                      // 0x20
    Inner_1401B0310 tFirst;       // 0x28
    Inner_1401B0310 tSecond;      // 0x70
    Inner_1401B0310 tThird;       // 0xB8
    Pair_1401B0310 t100;          // 0x100
    char b108;                    // 0x108
};

// The record's compiler-generated copy assignment.
// 0x00000001401B0310
Record_1401B0310* sub_00000001401B0310(Record_1401B0310* pThis, Record_1401B0310* pRight)
{
    *pThis = *pRight;
    return pThis;
}
