struct D2MemberStrc
{
    char pad0x00[8];
};

struct D2ObjectStrc
{
    char pad0x00[0x40];
    D2MemberStrc tMember;                   // 0x40
};

void sub_0000000140E838F0(D2MemberStrc* pMember);   // 0x0000000140E838F0

// 0x0000000140E82DC0
D2ObjectStrc* sub_0000000140E82DC0(D2ObjectStrc* pObject)
{
    sub_0000000140E838F0(&pObject->tMember);
    return pObject;
}
