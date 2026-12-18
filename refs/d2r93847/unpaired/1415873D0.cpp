// FMOD (fmod4) API wrapper: validates the handle (0x141594D10) and forwards to the implementation (0x14158AAA0).

int sub_0000000141594D10(void* hHandle, void** ppImpl);   // 0x0000000141594D10
int sub_000000014158AAA0(void* pImpl);   // 0x000000014158AAA0

// 0x00000001415873D0
int sub_00000001415873D0(void* hHandle)
{
    void* pImpl;
    int nResult = sub_0000000141594D10(hHandle, &pImpl);
    if (nResult != 0)
    {
        return nResult;
    }

    return sub_000000014158AAA0(pImpl);
}
