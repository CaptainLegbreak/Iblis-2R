// iblis: fp:fast
// Applies a new value to a control and refreshes it when the value or scale is zero.
struct Control_140FAEA20
{
    char aPad0[0x148];
    float fScale;
    int nMode;
};

void sub_0000000140FAEA70(Control_140FAEA20* pControl, const float* pValue);   // 0x0000000140FAEA70
// iblis: differs the same object under the type this unit uses
void sub_0000000140FAF2E0(Control_140FAEA20* pControl, int nFlags);   // 0x0000000140FAF2E0
// iblis: differs the same object under the type this unit uses
void sub_00000001407EC940(Control_140FAEA20* pControl);   // 0x00000001407EC940
// iblis: differs the same object under the type this unit uses

// 0x0000000140FAEA20
bool sub_0000000140FAEA20(Control_140FAEA20* pControl, const float* pValue)
{
    sub_0000000140FAEA70(pControl, pValue);
    if (pControl->nMode == 1)
        sub_0000000140FAF2E0(pControl, 0);
    if (!*pValue || !pControl->fScale)
        sub_00000001407EC940(pControl);
    return true;
}
