// 0x0000000141588950  looks the handle up (0x1415A0500) and, when found, applies the float to it through 0x14159E3D0 with
// the flag true; returns the lookup's error, else the setter's result
// D2R-only (one of a pair: 0x141588950 true, 0x141588B10 false).

int sub_00000001415A0500(void* hHandle, void** ppObject);   // 0x00000001415A0500
int sub_000000014159E3D0(void* pObject, float fValue, bool bFlag);   // 0x000000014159E3D0

// 0x0000000141588950
int sub_0000000141588950(void* hHandle, float fValue)
{
    void* pObject;
    int nResult = sub_00000001415A0500(hHandle, &pObject);
    if (nResult == 0)
    {
        nResult = sub_000000014159E3D0(pObject, fValue, true);
    }
    return nResult;
}
