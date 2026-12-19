extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned __int64 nSize);
#pragma intrinsic(memset)
struct sub_000000014099B4E0_Value
{
    int nType;
    unsigned char aData[10];
};
class sub_000000014099B4E0_Owner { public: sub_000000014099B4E0_Value GetValue(); };

// 0x000000014099B4E0
sub_000000014099B4E0_Value sub_000000014099B4E0_Owner::GetValue()
{
    sub_000000014099B4E0_Value value;
    memset(value.aData, 0, sizeof(value.aData));
    value.nType = 1;
    value.aData[0] = (*(unsigned char**)((char*)this + 0x28))[0x6C];
    return value;
}
