struct Result_140C55660 { int nValue; int bValid; };
struct Obj_140C55660
{
    char pad[0x878];
    int nValue;
    Result_140C55660 sub_0000000140C55660() const;
};

// 0x0000000140C55660
Result_140C55660 Obj_140C55660::sub_0000000140C55660() const
{
    Result_140C55660 result;
    result.nValue = nValue;
    result.bValid = 1;
    return result;
}
