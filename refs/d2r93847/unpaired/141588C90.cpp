// Looks the handle up (0x1415A11E0) and, when that succeeds, applies the float to the found object (0x1415A0F60). Written
// from the disassembly.

int sub_00000001415A11E0(void* hHandle, void** ppObject);   // 0x00000001415A11E0
int sub_00000001415A0F60(void* pObject, float fValue);   // 0x00000001415A0F60

// 0x0000000141588C90
int sub_0000000141588C90(void* hHandle, float fValue)
{
    void* pObject;
    int nResult = sub_00000001415A11E0(hHandle, &pObject);
    if (nResult == 0)
        nResult = sub_00000001415A0F60(pObject, fValue);
    return nResult;
}
