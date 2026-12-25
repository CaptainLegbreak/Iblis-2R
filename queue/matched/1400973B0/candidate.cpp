struct State_1407EA880;
extern int g_0000000141E79244;   // 0x0000000141E79244
State_1407EA880* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs the same parameters, under the types this unit uses

struct State_1407EA880
{
    char aUnknown0000[0x66A0];
    int nField66A0;                         // 0x66A0
};

struct Holder_1400973B0;

// Stores a new level when it differs from the current one, and its complement to 5.
// 0x00000001400973B0
void sub_00000001400973B0(Holder_1400973B0* pHolder, const int* pValue)
{
    int nValue = *pValue;
    State_1407EA880* pState = sub_00000001407EA880();
    int nLevel = (unsigned char)nValue;
    if (pState->nField66A0 != nLevel)
    {
        pState->nField66A0 = nLevel;
        g_0000000141E79244 = 5 - nLevel;
    }
}
