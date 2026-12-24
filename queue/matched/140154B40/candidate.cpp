// Written from the disassembly.

// Returns an empty optional-like result: 16 bytes of value, then the flag that says it is set.
struct Result
{
    void* pValue;
    void* pExtra;
    bool bHasValue;   // +0x10
};

// 0x0000000140154B40
Result* sub_0000000140154B40(void* pThis, Result* pResult)
{
    pResult->bHasValue = false;
    return pResult;
}
