struct D2Value1414FAA90Strc
{
    D2Value1414FAA90Strc(const D2Value1414FAA90Strc& tOther);   // 0x000000014133F750

    char aData[16];                     // 0x00
};

struct D2Object1414FAA90Strc
{
    char pad0x00[0x40];
    D2Value1414FAA90Strc tValue;             // 0x40

    D2Value1414FAA90Strc Get();
};

// 0x00000001414FAA90
D2Value1414FAA90Strc D2Object1414FAA90Strc::Get()
{
    return tValue;
}
