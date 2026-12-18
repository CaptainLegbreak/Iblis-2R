// D2R-only (an FMOD-style C API wrapper): validates the handle into its object, then forwards the argument.
// Written from the disassembly.



int sub_00000001415A0500(void* hHandle, void** ppObject);   // 0x00000001415A0500
int sub_000000014159CDC0(void* pObject, void* pArg);   // 0x000000014159CDC0

// 0x0000000141588800
int sub_0000000141588800(void* hHandle, void* pArg)
{
    void* pObject;
    const int nResult = sub_00000001415A0500(hHandle, &pObject);
    if (nResult != 0)
    {
        return nResult;
    }
    return sub_000000014159CDC0(pObject, pArg);
}
