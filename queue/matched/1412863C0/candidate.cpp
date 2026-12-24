// A member function returning a two-byte record by hidden pointer (rdx), both bytes set to 1.

struct sub_00000001412863C0_Result
{
    bool bFirst;
    bool bSecond;
};

class sub_00000001412863C0_Class
{
public:
    sub_00000001412863C0_Result sub_00000001412863C0();
};

// 0x00000001412863C0
sub_00000001412863C0_Result sub_00000001412863C0_Class::sub_00000001412863C0()
{
    sub_00000001412863C0_Result result;
    result.bFirst = true;
    result.bSecond = true;
    return result;
}
