struct sub_000000014099E940_Value
{
    int nType;
    union { unsigned char nByte; int nValue4; };
    int nValue8;
    short nValueC;
    sub_000000014099E940_Value() { nType = 0; nValue4 = 0; nValue8 = 0; nValueC = 0; }
};
class sub_000000014099E940_Owner { public: sub_000000014099E940_Value GetValue(); };

// 0x000000014099E940
sub_000000014099E940_Value sub_000000014099E940_Owner::GetValue()
{
    sub_000000014099E940_Value value;
    value.nType = 1;
    value.nByte = (*(unsigned char**)((char*)this + 0x38))[0x6C];
    return value;
}
