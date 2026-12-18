// D2R-only (an FMOD-style C API wrapper): validates the handle into its object, then forwards the argument.
// Written from the disassembly.



int sub_0000000141594D10(void* hHandle, void** ppObject);   // 0x0000000141594D10
int sub_000000014158FBD0(void* pObject, void* pArg);   // 0x000000014158FBD0

// 0x0000000141587890
int sub_0000000141587890(void* hHandle, void* pArg)
{
    void* pObject;
    const int nResult = sub_0000000141594D10(hHandle, &pObject);
    if (nResult != 0)
    {
        return nResult;
    }
    return sub_000000014158FBD0(pObject, pArg);
}
