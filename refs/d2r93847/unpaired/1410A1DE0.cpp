// Member returning a small result by value ({1, 0}) after passing a copy of it to the callback argument with a
// null first argument and the last argument. Written from the disassembly.

struct sub_00000001410A1DE0_Result
{
    bool bSuccess;                                   // +0x00
    unsigned char nState;                            // +0x01
    int nValue;                                      // +0x04
};

typedef void (*sub_00000001410A1DE0_Callback)(void* pContext, sub_00000001410A1DE0_Result tResult, void* pArg);

struct sub_00000001410A1DE0_Owner
{
    sub_00000001410A1DE0_Result sub_00000001410A1DE0(void* pUnused, sub_00000001410A1DE0_Callback pfCallback, void* pArg);
};

// 0x00000001410A1DE0
sub_00000001410A1DE0_Result sub_00000001410A1DE0_Owner::sub_00000001410A1DE0(void* pUnused, sub_00000001410A1DE0_Callback pfCallback, void* pArg)
{
    sub_00000001410A1DE0_Result tResult;
    tResult.bSuccess = true;
    tResult.nState = 0;
    tResult.nValue = 0;
    pfCallback(nullptr, tResult, pArg);
    return tResult;
}
