// Looks the handle up (0x1415A0500) and, when that succeeds, applies the float to the found object (0x14159CD80). Written
// from the disassembly.

int sub_00000001415A0500(void* hHandle, void** ppObject);   // 0x00000001415A0500
int sub_000000014159CD80(void* pObject, float fValue);   // 0x000000014159CD80

// 0x00000001415887C0
int sub_00000001415887C0(void* hHandle, float fValue)
{
    void* pObject;
    int nResult = sub_00000001415A0500(hHandle, &pObject);
    if (nResult == 0)
        nResult = sub_000000014159CD80(pObject, fValue);
    return nResult;
}
