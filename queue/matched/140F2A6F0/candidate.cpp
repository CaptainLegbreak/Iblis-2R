// iblis: fp:fast
// Applies a new value to a control and refreshes it when the value or scale is zero.
struct Control_140F2A6F0
{
    char aPad0[0x148];
    float fScale;
    int nMode;
};

void sub_0000000140F2A740(Control_140F2A6F0* pControl, const float* pValue);   // 0x0000000140F2A740
// iblis: differs the same object under the type this unit uses
void sub_0000000140F2AFB0(Control_140F2A6F0* pControl, int nFlags);   // 0x0000000140F2AFB0
// iblis: differs the same object under the type this unit uses
void sub_000000014077B820(Control_140F2A6F0* pControl);   // 0x000000014077B820
// iblis: differs the same object under the type this unit uses

// 0x0000000140F2A6F0
bool sub_0000000140F2A6F0(Control_140F2A6F0* pControl, const float* pValue)
{
    sub_0000000140F2A740(pControl, pValue);
    if (pControl->nMode == 1)
        sub_0000000140F2AFB0(pControl, 0);
    if (!*pValue || !pControl->fScale)
        sub_000000014077B820(pControl);
    return true;
}
