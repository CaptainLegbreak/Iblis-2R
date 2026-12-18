// D2R-only (an FMOD-style C API wrapper): validates the handle into its object, then forwards the argument.
// Written from the disassembly.



struct sub_0000000141588DA0_Impl;

int sub_000000014159A050(void* hHandle, sub_0000000141588DA0_Impl** ppImpl);   // 0x000000014159A050
int sub_00000001415A4B50(sub_0000000141588DA0_Impl* pObject, void* pArg);   // 0x00000001415A4B50

// 0x0000000141588D40
int sub_0000000141588D40(void* hHandle, void* pArg)
{
    sub_0000000141588DA0_Impl* pObject;
    const int nResult = sub_000000014159A050(hHandle, &pObject);
    if (nResult != 0)
    {
        return nResult;
    }
    return sub_00000001415A4B50(pObject, pArg);
}
