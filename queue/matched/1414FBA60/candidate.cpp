struct D2Value1414FBA60Strc
{
    D2Value1414FBA60Strc(const D2Value1414FBA60Strc& tOther);   // 0x000000014133F750

    char aData[16];                     // 0x00
};

struct D2Object1414FBA60Strc
{
    void* p0;                           // 0x00
    D2Value1414FBA60Strc tValue;             // 0x8

    D2Value1414FBA60Strc Get();
};

// 0x00000001414FBA60
D2Value1414FBA60Strc D2Object1414FBA60Strc::Get()
{
    return tValue;
}
