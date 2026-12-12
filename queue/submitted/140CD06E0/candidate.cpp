struct Result_140CD06E0 { int nValue; int bValid; };
struct Obj_140CD06E0
{
    char pad[0x878];
    int nValue;
    Result_140CD06E0 sub_0000000140CD06E0() const;
};

// 0x0000000140CD06E0
Result_140CD06E0 Obj_140CD06E0::sub_0000000140CD06E0() const
{
    Result_140CD06E0 result;
    result.nValue = nValue;
    result.bValid = 1;
    return result;
}
