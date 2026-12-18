// D2R-only (an FMOD-style C API wrapper): validates the handle into its object, then forwards the argument.
// Written from the disassembly.



int sub_0000000141594D10(void* hHandle, void** ppObject);   // 0x0000000141594D10
int sub_00000001415902A0(void* pObject, void* pArg);   // 0x00000001415902A0

// 0x00000001415879B0
int sub_00000001415879B0(void* hHandle, void* pArg)
{
    void* pObject;
    const int nResult = sub_0000000141594D10(hHandle, &pObject);
    if (nResult != 0)
    {
        return nResult;
    }
    return sub_00000001415902A0(pObject, pArg);
}
