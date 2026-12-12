extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned __int64 nSize);
#pragma intrinsic(memset)
struct sub_000000014099E940_Value
{
    int nType;
    unsigned char aData[10];
};
class sub_000000014099E940_Owner { public: sub_000000014099E940_Value GetValue(); };

// 0x000000014099E940
sub_000000014099E940_Value sub_000000014099E940_Owner::GetValue()
{
    sub_000000014099E940_Value value;
    memset(value.aData, 0, sizeof(value.aData));
    value.nType = 1;
    value.aData[0] = (*(unsigned char**)((char*)this + 0x38))[0x6C];
    return value;
}
