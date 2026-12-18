int sub_00000001415A0500(void* hHandle, void** ppImpl);   // 0x00000001415A0500
int sub_000000014159DA10(void* pImpl, int nValue);   // 0x000000014159DA10

// 0x00000001415888A0
int sub_00000001415888A0(void* hHandle, int nValue)
{
    void* pImpl;
    int nResult = sub_00000001415A0500(hHandle, &pImpl);
    if (nResult)
    {
        return nResult;
    }

    return sub_000000014159DA10(pImpl, nValue);
}
