// FMOD (fmod4) API wrapper: validates the handle (0x1415A0500) and forwards to the implementation (0x14159F450).

int sub_00000001415A0500(void* hHandle, void** ppImpl);   // 0x00000001415A0500
int sub_000000014159F450(void* pImpl);   // 0x000000014159F450

// 0x0000000141588B50
int sub_0000000141588B50(void* hHandle)
{
    void* pImpl;
    int nResult = sub_00000001415A0500(hHandle, &pImpl);
    if (nResult != 0)
    {
        return nResult;
    }

    return sub_000000014159F450(pImpl);
}
