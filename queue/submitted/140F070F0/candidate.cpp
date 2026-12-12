struct D2MemberStrc
{
    char pad0x00[8];
};

struct D2ObjectStrc
{
    char pad0x00[0x40];
    D2MemberStrc tMember;                   // 0x40
};

void sub_0000000140F07C20(D2MemberStrc* pMember);   // 0x0000000140F07C20

// 0x0000000140F070F0
D2ObjectStrc* sub_0000000140F070F0(D2ObjectStrc* pObject)
{
    sub_0000000140F07C20(&pObject->tMember);
    return pObject;
}
