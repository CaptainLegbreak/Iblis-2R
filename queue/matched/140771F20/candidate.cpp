struct sub_0000000140771F20_Result
{
    int nFirst;
    int nSecond;
    int nThird;
};

class sub_0000000140771F20_Owner
{
public:
    sub_0000000140771F20_Result Query(void* pArg, int* pStatus);
};

// 0x0000000140771F20
sub_0000000140771F20_Result sub_0000000140771F20_Owner::Query(void* pArg, int* pStatus)
{
    *pStatus = 0;
    sub_0000000140771F20_Result result;
    result.nFirst = 0;
    result.nSecond = 0;
    result.nThird = 0;
    return result;
}
