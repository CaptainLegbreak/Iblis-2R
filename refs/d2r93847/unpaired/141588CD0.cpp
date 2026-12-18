// FMOD (fmod4) API wrapper: validates the handle (0x1415A11E0) and forwards to the implementation (0x1415A1070).

int sub_00000001415A11E0(void* hHandle, void** ppImpl);   // 0x00000001415A11E0
int sub_00000001415A1070(void* pImpl);   // 0x00000001415A1070

// 0x0000000141588CD0
int sub_0000000141588CD0(void* hHandle)
{
    void* pImpl;
    int nResult = sub_00000001415A11E0(hHandle, &pImpl);
    if (nResult != 0)
    {
        return nResult;
    }

    return sub_00000001415A1070(pImpl);
}
