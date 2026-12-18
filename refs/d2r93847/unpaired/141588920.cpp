int sub_00000001415A0500(void* hHandle, void** ppImpl);   // 0x00000001415A0500
int sub_000000014159DED0(void* pImpl, int nValue);   // 0x000000014159DED0

// 0x0000000141588920
int sub_0000000141588920(void* hHandle, int nValue)
{
    void* pImpl;
    int nResult = sub_00000001415A0500(hHandle, &pImpl);
    if (nResult)
    {
        return nResult;
    }

    return sub_000000014159DED0(pImpl, nValue);
}
