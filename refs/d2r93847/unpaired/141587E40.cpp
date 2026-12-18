int sub_0000000141594D10(void* hHandle, void** ppImpl);   // 0x0000000141594D10
int sub_00000001415927B0(void* pImpl, int nValue);   // 0x00000001415927B0

// 0x0000000141587E40
int sub_0000000141587E40(void* hHandle, int nValue)
{
    void* pImpl;
    int nResult = sub_0000000141594D10(hHandle, &pImpl);
    if (nResult)
    {
        return nResult;
    }

    return sub_00000001415927B0(pImpl, nValue);
}
