// Looks the handle up (0x1415A0500) and, when that succeeds, applies the float to the found object (0x14159CD20). Written
// from the disassembly.

int sub_00000001415A0500(void* hHandle, void** ppObject);   // 0x00000001415A0500
int sub_000000014159CD20(void* pObject, float fValue);   // 0x000000014159CD20

// 0x0000000141588780
int sub_0000000141588780(void* hHandle, float fValue)
{
    void* pObject;
    int nResult = sub_00000001415A0500(hHandle, &pObject);
    if (nResult == 0)
        nResult = sub_000000014159CD20(pObject, fValue);
    return nResult;
}
