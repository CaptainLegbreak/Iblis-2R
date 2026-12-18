// 0x00000001417E5020  builds the result through 0x141806590 when the mode is 1, else returns it null
// D2R-only (bgs-sdk area): a factory returning an 8-byte handle through the hidden result pointer.

struct sub_00000001417E5020_Handle
{
    void* pObject;                                     // +0x00
};

void sub_0000000141806590(sub_00000001417E5020_Handle* pResult);   // 0x0000000141806590

struct sub_00000001417E5020_Factory
{
    sub_00000001417E5020_Handle* sub_00000001417E5020(sub_00000001417E5020_Handle* pResult, int nMode);
};

// 0x00000001417E5020
sub_00000001417E5020_Handle* sub_00000001417E5020_Factory::sub_00000001417E5020(sub_00000001417E5020_Handle* pResult, int nMode)
{
    if (nMode == 1)
    {
        sub_0000000141806590(pResult);
        return pResult;
    }
    pResult->pObject = nullptr;
    return pResult;
}
