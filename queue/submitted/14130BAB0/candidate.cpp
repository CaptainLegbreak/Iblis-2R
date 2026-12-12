// A member function returning a two-byte record by hidden pointer (rdx), both bytes set to 1.

struct sub_000000014130BAB0_Result
{
    bool bFirst;
    bool bSecond;
};

class sub_000000014130BAB0_Class
{
public:
    sub_000000014130BAB0_Result sub_000000014130BAB0();
};

// 0x000000014130BAB0
sub_000000014130BAB0_Result sub_000000014130BAB0_Class::sub_000000014130BAB0()
{
    sub_000000014130BAB0_Result result;
    result.bFirst = true;
    result.bSecond = true;
    return result;
}
