struct Result_1406078C0 { int nValue; int bValid; };
struct Obj_1406078C0
{
    char pad[0x560];
    int nValue;
    Result_1406078C0 sub_00000001406078C0() const;
};

// 0x00000001406078C0
Result_1406078C0 Obj_1406078C0::sub_00000001406078C0() const
{
    Result_1406078C0 result;
    result.nValue = nValue;
    result.bValid = 1;
    return result;
}
