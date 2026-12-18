// Constructor from a (pointer, pointer) pair: 0x1401732D0 builds the member at +0x18 from both halves.

struct sub_0000000141337FB0_Pair
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

struct sub_0000000141337FB0_Member
{
    void* pValue;                                    // +0x00

    void Assign(void* pFirst, void* pSecond);   // 0x00000001401732D0
};

struct sub_0000000141337FB0_Object
{
    char _unk0x00[0x18];
    sub_0000000141337FB0_Member tMember;             // +0x18

    sub_0000000141337FB0_Object(const sub_0000000141337FB0_Pair& tPair);
};

// 0x0000000141337FB0
sub_0000000141337FB0_Object::sub_0000000141337FB0_Object(const sub_0000000141337FB0_Pair& tPair)
{
    tMember.Assign(tPair.pFirst, tPair.pSecond);
}
