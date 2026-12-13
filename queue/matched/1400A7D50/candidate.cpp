extern "C" int abs(int nValue);
#pragma intrinsic(abs)

char* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the global state block, which this function uses; the established void() drops it

// Applies a setting value: level |5 - n| (only 0..4 is stored, flagging a change), a flag for n >= 4, and n - 2.
// 0x00000001400A7D50
void sub_00000001400A7D50(void* pContext, const int* pValue)
{
    int nValue = *pValue;
    char* pState = sub_000000014085BA30();
    unsigned char nLevel = (unsigned char)abs(5 - nValue);
    if (nLevel <= 4)
    {
        pState[0x66A1] = nLevel;
        if (nLevel != (unsigned char)pState[0x16099])
        {
            pState[0x129041] = 1;
            pState[0x16099] = nLevel;
        }
    }
    sub_000000014085BA30()[0x667C] = nValue >= 4;
    sub_000000014085BA30()[0x66A2] = (char)(nValue - 2);
}
