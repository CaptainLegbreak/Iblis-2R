// D2R-only (an FMOD-style C API wrapper): validates the handle into its object, then forwards the argument.
// Written from the disassembly.



int sub_00000001415A11E0(void* hHandle, void** ppObject);   // 0x00000001415A11E0
int sub_00000001415A0740(void* pObject, void* pArg);   // 0x00000001415A0740

// 0x0000000141588BC0
int sub_0000000141588BC0(void* hHandle, void* pArg)
{
    void* pObject;
    const int nResult = sub_00000001415A11E0(hHandle, &pObject);
    if (nResult != 0)
    {
        return nResult;
    }
    return sub_00000001415A0740(pObject, pArg);
}
