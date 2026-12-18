// Forwards the key to 0x141C039E0 on the member at +0x138 of the block 0x141BDF4A0 returns and returns its result
// (by hidden pointer); the object itself is not used.

struct sub_0000000141BE0220_Result
{
    sub_0000000141BE0220_Result(const sub_0000000141BE0220_Result& tOther);

    void* a;
    void* b;
};

struct sub_0000000141BE0220_Member
{
    sub_0000000141BE0220_Result sub_0000000141C039E0(void* pKey);   // 0x0000000141C039E0
};

struct ProfilerThreadBlock_F4A0
{
    char _unk0x000[0x138];
    sub_0000000141BE0220_Member tMember138;          // +0x138
};

ProfilerThreadBlock_F4A0* sub_0000000141BDF4A0();   // 0x0000000141BDF4A0

struct sub_0000000141BE0220_Object
{
    sub_0000000141BE0220_Result sub_0000000141BE0220(void* pKey);
};

// 0x0000000141BE0220
sub_0000000141BE0220_Result sub_0000000141BE0220_Object::sub_0000000141BE0220(void* pKey)
{
    return sub_0000000141BDF4A0()->tMember138.sub_0000000141C039E0(pKey);
}
