// The element range handed to the output (base, count, stride).
struct Range_0000000140FCAB70
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C

    Range_0000000140FCAB70() : pBase(nullptr), nCount(0), nStride(0) {}
};

struct FieldInfo_140FCE9E0
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C
    int nKind;              // 0x10

    Range_0000000140FCAB70 GetRange() const
    {
        Range_0000000140FCAB70 tRange;
        tRange.pBase = pBase;
        tRange.nCount = nCount;
        tRange.nStride = nStride;
        return tRange;
    }
};

struct Context_140FCE9E0;

class Output_0000000140FCAB70
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual bool Write(const Range_0000000140FCAB70& tRange);
};

// Per-element callback for kind 0x21 fields: narrows the field to [nFirst, nLast) and writes it, or writes an
// empty range when the field is of another kind.
// 0x0000000140FCAB70
bool sub_0000000140FCAB70(Context_140FCE9E0* pContext, const FieldInfo_140FCE9E0* pInfo, int nFirst, int nLast, void* pOut)
{
    FieldInfo_140FCE9E0 tInfo = *pInfo;
    tInfo.pBase += (unsigned int)(tInfo.nStride * nFirst);
    tInfo.nCount = nLast - nFirst;
    if (tInfo.nKind == 0x21)
    {
        Range_0000000140FCAB70 tRange = *reinterpret_cast<Range_0000000140FCAB70*>(&tInfo);
        return static_cast<Output_0000000140FCAB70*>(pOut)->Write(tRange);
    }
    return static_cast<Output_0000000140FCAB70*>(pOut)->Write(Range_0000000140FCAB70());
}
