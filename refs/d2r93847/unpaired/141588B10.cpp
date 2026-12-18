// 0x0000000141588B10  looks the handle up (0x1415A0500) and, when found, applies the float to it through 0x14159F2E0 with
// the flag false; returns the lookup's error, else the setter's result
// D2R-only (one of a pair: 0x141588950 true, 0x141588B10 false).

int sub_00000001415A0500(void* hHandle, void** ppObject);   // 0x00000001415A0500
int sub_000000014159F2E0(void* pObject, float fValue, bool bFlag);   // 0x000000014159F2E0

// 0x0000000141588B10
int sub_0000000141588B10(void* hHandle, float fValue)
{
    void* pObject;
    int nResult = sub_00000001415A0500(hHandle, &pObject);
    if (nResult == 0)
    {
        nResult = sub_000000014159F2E0(pObject, fValue, false);
    }
    return nResult;
}
