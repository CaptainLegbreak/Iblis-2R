// D2R-only (an FMOD-style C API wrapper): validates the handle into its object, then forwards the flag.
// Written from the disassembly.



int sub_00000001415A0500(void* hHandle, void** ppObject);   // 0x00000001415A0500
int sub_000000014159E4B0(void* pObject, bool bArg);   // 0x000000014159E4B0

// 0x0000000141588990
int sub_0000000141588990(void* hHandle, bool bArg)
{
    void* pObject;
    const int nResult = sub_00000001415A0500(hHandle, &pObject);
    if (nResult != 0)
    {
        return nResult;
    }
    return sub_000000014159E4B0(pObject, bArg);
}
