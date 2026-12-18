// FMOD (fmod4) API wrapper: validates the handle (0x141594D10) and forwards to the implementation (0x141591960).

int sub_0000000141594D10(void* hHandle, void** ppImpl);   // 0x0000000141594D10
int sub_0000000141591960(void* pImpl);   // 0x0000000141591960

// 0x0000000141587C00
int sub_0000000141587C00(void* hHandle)
{
    void* pImpl;
    int nResult = sub_0000000141594D10(hHandle, &pImpl);
    if (nResult != 0)
    {
        return nResult;
    }

    return sub_0000000141591960(pImpl);
}
