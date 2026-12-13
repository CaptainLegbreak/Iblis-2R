// Builds two tagged values on the stack (0x20 from this object's pointer and two ints, 0x21 empty) and passes them
// to 0x140FCC920 with mode 3.
struct Source_140FD1100
{
    void* pData;            // 0x00
    int nFirst;             // 0x08
    int nSecond;            // 0x0C
};

struct Value_140FD1100
{
    union
    {
        struct
        {
            void* pData;    // 0x00
            int nFirst;     // 0x08
            int nSecond;    // 0x0C
        } tRef;
        struct
        {
            unsigned long long nLow;    // 0x00
            unsigned long long nHigh;   // 0x08
        } tRaw;
    };
    int nType;              // 0x10

    Value_140FD1100() { tRaw.nLow = 0; tRaw.nHigh = 0; nType = 0x21; }
    Value_140FD1100(const Source_140FD1100& tSource)
    {
        tRef.pData = tSource.pData;
        tRef.nFirst = tSource.nFirst;
        tRef.nSecond = tSource.nSecond;
        nType = 0x20;
    }
};

void sub_0000000140FCC920(void* pTarget, int nUnknown, void* pArg, int nMode, int nFlags, const Value_140FD1100& tA, const Value_140FD1100& tB);   // 0x0000000140FCC920

// 0x0000000140FD1100
void sub_0000000140FD1100(const Source_140FD1100* pThis, void* pTarget, void* pArg)
{
    Value_140FD1100 tValue(*pThis);
    sub_0000000140FCC920(pTarget, 0, pArg, 3, 0, tValue, Value_140FD1100());
}
