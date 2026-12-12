struct Result_140677180 { int nValue; int bValid; };
struct Obj_140677180
{
    char pad[0x560];
    int nValue;
    Result_140677180 sub_0000000140677180() const;
};

// 0x0000000140677180
Result_140677180 Obj_140677180::sub_0000000140677180() const
{
    Result_140677180 result;
    result.nValue = nValue;
    result.bValid = 1;
    return result;
}
