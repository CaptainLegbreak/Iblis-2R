extern "C" float roundf(float fValue);
extern "C" float sqrtf(float fValue);
#pragma intrinsic(sqrtf)

char* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the global state block, which this function uses; the established void() drops it

// When snapping is on (+0x6703), rounds the square root of the value to the step at +0x6704 and squares it back.
// 0x0000000140885AC0
float sub_0000000140885AC0(float fValue)
{
    char* pState = sub_00000001407EA880();
    if (pState[0x66EB])
    {
        float fStep = *reinterpret_cast<float*>(pState + 0x66EC);
        float fRoot = roundf(sqrtf(fValue) * fStep) / fStep;
        return fRoot * fRoot;
    }
    return fValue;
}
