int sub_0000000141594D10(void* hHandle, void** ppImpl);   // 0x0000000141594D10
int sub_0000000141592040(void* pImpl, int nValue);   // 0x0000000141592040

// 0x0000000141587D80
int sub_0000000141587D80(void* hHandle, int nValue)
{
    void* pImpl;
    int nResult = sub_0000000141594D10(hHandle, &pImpl);
    if (nResult)
    {
        return nResult;
    }

    return sub_0000000141592040(pImpl, nValue);
}
