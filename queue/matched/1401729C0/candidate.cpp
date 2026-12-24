// Copies one record into another: the leading member, the plain fields and the three inner blocks.
struct SharedPtr_1400869B0;
struct String_14007A040;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Head_1401729C0
{
    long long a[2];
    Head_1401729C0& operator=(Head_1401729C0& tRight)
    {
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&tRight));
        return *this;
    }
};

struct Inner_1401729C0
{
    long long a[9];
    Inner_1401729C0& operator=(Inner_1401729C0& tRight)
    {
        (reinterpret_cast<String_14007A040*>(this))->MoveFrom(*(String_14007A040*)(reinterpret_cast<String_14007A040*>(&tRight)));
        return *this;
    }
};

struct Pair_1401729C0
{
    float fX;
    float fY;
};

struct Record_1401729C0
{
    Head_1401729C0 tHead;         // 0x00
    int n10;                      // 0x10
    long long n18;                // 0x18
    int n20;                      // 0x20
    Inner_1401729C0 tFirst;       // 0x28
    Inner_1401729C0 tSecond;      // 0x70
    Inner_1401729C0 tThird;       // 0xB8
    Pair_1401729C0 t100;          // 0x100
    char b108;                    // 0x108
};

// The record's compiler-generated copy assignment.
// 0x00000001401729C0
Record_1401729C0* sub_00000001401729C0(Record_1401729C0* pThis, Record_1401729C0* pRight)
{
    *pThis = *pRight;
    return pThis;
}
