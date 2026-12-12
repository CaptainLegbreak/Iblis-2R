struct sub_000000014099B380_Value
{
    int nType;
    union { unsigned char nByte; int nValue4; };
    int nValue8;
    short nValueC;
    
};
class sub_000000014099B380_Owner { public: sub_000000014099B380_Value GetValue(); };

// 0x000000014099B380
sub_000000014099B380_Value sub_000000014099B380_Owner::GetValue()
{
    unsigned char* pData = *(unsigned char**)((char*)this + 0x158); sub_000000014099B380_Value value; value.nValue4 = 0; value.nValue8 = 0; value.nValueC = 0; value.nType = 1; value.nByte = pData[0x6C]; return value;
}
