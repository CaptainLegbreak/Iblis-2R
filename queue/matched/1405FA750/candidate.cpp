struct Result_1405FA750 { int nValue; int bValid; };
struct Obj_1405FA750
{
    char pad[0x558];
    int nValue;
    Result_1405FA750 sub_00000001405FA750() const;
};

// 0x00000001405FA750
Result_1405FA750 Obj_1405FA750::sub_00000001405FA750() const
{
    Result_1405FA750 result;
    result.nValue = nValue;
    result.bValid = 1;
    return result;
}
