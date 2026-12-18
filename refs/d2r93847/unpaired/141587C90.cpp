int sub_0000000141594D10(void* hHandle, void** ppImpl);   // 0x0000000141594D10
int sub_0000000141591D30(void* pImpl, int nValue);   // 0x0000000141591D30

// 0x0000000141587C90
int sub_0000000141587C90(void* hHandle, int nValue)
{
    void* pImpl;
    int nResult = sub_0000000141594D10(hHandle, &pImpl);
    if (nResult)
    {
        return nResult;
    }

    return sub_0000000141591D30(pImpl, nValue);
}
