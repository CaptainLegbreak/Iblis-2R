// Reads a group field: enters one recursion level, lets the message parse itself, leaves the level, and checks that the
// stream ended on the group's end tag.
struct CodedInputStream_1409F2890
{
    char pad0[0x20];
    unsigned int nLastTag;          // 0x20
    char pad24[0x14];
    int nRecursionDepth;            // 0x38
    int nRecursionLimit;            // 0x3C
};

struct MessageLite_1409F2890
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool MergePartialFromCodedStream(CodedInputStream_1409F2890* pInput);
};

// 0x00000001409F2890
bool sub_00000001409F2890(int nFieldNumber, CodedInputStream_1409F2890* pInput, MessageLite_1409F2890* pValue)
{
    ++pInput->nRecursionDepth;
    if (pInput->nRecursionDepth > pInput->nRecursionLimit)
        return false;
    if (!pValue->MergePartialFromCodedStream(pInput))
        return false;
    if (pInput->nRecursionDepth > 0)
        --pInput->nRecursionDepth;
    if (pInput->nLastTag != ((nFieldNumber << 3) | 4))
        return false;
    return true;
}
