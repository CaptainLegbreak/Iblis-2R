struct sub_00000001413C0210_Handle
{
    void* pValue;
};

sub_00000001413C0210_Handle* sub_000000014141F300(void* pSource, sub_00000001413C0210_Handle* pResult);   // 0x000000014141F300

// 0x00000001413C0210
sub_00000001413C0210_Handle* sub_00000001413C0210(char* pSelf, sub_00000001413C0210_Handle* pResult)
{
    sub_00000001413C0210_Handle tHandle;
    *pResult = *sub_000000014141F300(pSelf + 0x18, &tHandle);
    return pResult;
}
