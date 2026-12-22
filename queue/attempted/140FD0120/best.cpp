// Tags five 16-byte values with their kinds (0x22, 0x21, 0x21, 0x1F and 0x19) and passes them on to 0x140FCDAC0.
struct Value_140FD0120
{
    unsigned long long nLow;                // 0x00
    unsigned int nMid;                      // 0x08
    unsigned int nHigh;                     // 0x0C
};

struct TaggedValue_140FD0120
{
    Value_140FD0120 tValue;                 // 0x00
    int nKind;                              // 0x10
};

struct Target_140FCDAC0;
void sub_0000000140FCDAC0(Target_140FCDAC0* pTarget, void* pReserved, const TaggedValue_140FD0120* pFirst,
    const TaggedValue_140FD0120* pSecond, const TaggedValue_140FD0120* pThird, const TaggedValue_140FD0120* pFourth,
    const TaggedValue_140FD0120* pFifth);   // 0x0000000140FCDAC0

// 0x0000000140FD0120
void sub_0000000140FD0120(const Value_140FD0120& tFirst, Target_140FCDAC0* pTarget, const Value_140FD0120& tSecond,
    const Value_140FD0120& tThird, const Value_140FD0120& tFourth, const Value_140FD0120& tFifth)
{
    TaggedValue_140FD0120 tTaggedFirst = { tFirst, 0x22 };
    TaggedValue_140FD0120 tTaggedSecond = { tSecond, 0x21 };
    TaggedValue_140FD0120 tTaggedThird = { tThird, 0x21 };
    TaggedValue_140FD0120 tTaggedFourth = { tFourth, 0x1F };
    TaggedValue_140FD0120 tTaggedFifth = { tFifth, 0x19 };
    sub_0000000140FCDAC0(pTarget, nullptr, &tTaggedFirst, &tTaggedSecond, &tTaggedThird, &tTaggedFourth, &tTaggedFifth);
}
