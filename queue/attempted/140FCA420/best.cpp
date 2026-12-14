// The element range handed to the output (base, count, stride).
struct Range_0000000140FCA420
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C

    Range_0000000140FCA420() : pBase(nullptr), nCount(0), nStride(0) {}
};

struct FieldInfo_140FCE9E0 : Range_0000000140FCA420
{
    int nKind;              // 0x10
};

struct Context_140FCE9E0;

class Output_0000000140FCA420
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool Write(Range_0000000140FCA420 tRange);
};

// Per-element callback for kind 0x19 fields: narrows the field to [nFirst, nLast) and writes it, or writes an
// empty range when the field is of another kind.
// 0x0000000140FCA420
bool sub_0000000140FCA420(Context_140FCE9E0* pContext, const FieldInfo_140FCE9E0* pInfo, int nFirst, int nLast, void* pOut)
{
    FieldInfo_140FCE9E0 tInfo = *pInfo;
    tInfo.pBase += (unsigned int)(tInfo.nStride * nFirst);
    tInfo.nCount = nLast - nFirst;
    Output_0000000140FCA420* pOutput = static_cast<Output_0000000140FCA420*>(pOut);
    if (tInfo.nKind == 0x19)
        return pOutput->Write(tInfo);
    return pOutput->Write(Range_0000000140FCA420());
}
