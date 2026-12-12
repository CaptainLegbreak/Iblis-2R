struct Result_14066A090 { int nValue; int bValid; };
struct Obj_14066A090
{
    char pad[0x558];
    int nValue;
    Result_14066A090 sub_000000014066A090() const;
};

// 0x000000014066A090
Result_14066A090 Obj_14066A090::sub_000000014066A090() const
{
    Result_14066A090 result;
    result.nValue = nValue;
    result.bValid = 1;
    return result;
}
