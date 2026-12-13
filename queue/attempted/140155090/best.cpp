// When armed, calls 0x140155100 with the stored target and copies of the two referenced 16-byte values.

struct __declspec(align(16)) Value_140155090
{
    unsigned long long nLow;                    // 0x00
    unsigned long long nHigh;                   // 0x08

    Value_140155090() {}
};

struct Call_140155090
{
    void* pTarget;                              // 0x00
    const Value_140155090* pFirst;              // 0x08
    const Value_140155090* pSecond;             // 0x10
    bool bArmed;                                // 0x18
};

void sub_0000000140155100(void* pTarget, Value_140155090 tFirst, Value_140155090 tSecond);   // 0x0000000140155100

inline void Invoke_140155090(void* pTarget, Value_140155090 tFirst, Value_140155090 tSecond)
{
    sub_0000000140155100(pTarget, tFirst, tSecond);
}

// 0x0000000140155090
void sub_0000000140155090(Call_140155090* pCall)
{
    if (pCall->bArmed)
    {
        Value_140155090 tSecond;
        tSecond.nLow = pCall->pSecond->nLow;
        tSecond.nHigh = pCall->pSecond->nHigh;
        Value_140155090 tFirst;
        tFirst.nLow = pCall->pFirst->nLow;
        tFirst.nHigh = pCall->pFirst->nHigh;
        Invoke_140155090(pCall->pTarget, tFirst, tSecond);
    }
}
