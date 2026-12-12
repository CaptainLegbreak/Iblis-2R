struct sub_00000001407E3040_Result
{
    int nFirst;
    int nSecond;
    int nThird;
};

class sub_00000001407E3040_Owner
{
public:
    sub_00000001407E3040_Result Query(void* pArg, int* pStatus);
};

// 0x00000001407E3040
sub_00000001407E3040_Result sub_00000001407E3040_Owner::Query(void* pArg, int* pStatus)
{
    *pStatus = 0;
    sub_00000001407E3040_Result result;
    result.nFirst = 0;
    result.nSecond = 0;
    result.nThird = 0;
    return result;
}
