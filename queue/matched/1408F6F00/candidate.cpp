extern "C" float roundf(float fValue);
extern "C" float sqrtf(float fValue);
#pragma intrinsic(sqrtf)

char* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the global state block, which this function uses; the established void() drops it

// When snapping is on (+0x6703), rounds the square root of the value to the step at +0x6704 and squares it back.
// 0x00000001408F6F00
float sub_00000001408F6F00(float fValue)
{
    char* pState = sub_000000014085BA30();
    if (pState[0x6703])
    {
        float fStep = *reinterpret_cast<float*>(pState + 0x6704);
        float fRoot = roundf(sqrtf(fValue) * fStep) / fStep;
        return fRoot * fRoot;
    }
    return fValue;
}
