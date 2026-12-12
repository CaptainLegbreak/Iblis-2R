extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned __int64 nSize);
#pragma intrinsic(memset)
struct sub_000000014099B380_Value
{
    int nType;
    unsigned char aData[10];
};
class sub_000000014099B380_Owner { public: sub_000000014099B380_Value GetValue(); };

// 0x000000014099B380
sub_000000014099B380_Value sub_000000014099B380_Owner::GetValue()
{
    sub_000000014099B380_Value value;
    memset(value.aData, 0, sizeof(value.aData));
    value.nType = 1;
    value.aData[0] = (*(unsigned char**)((char*)this + 0x158))[0x6C];
    return value;
}
