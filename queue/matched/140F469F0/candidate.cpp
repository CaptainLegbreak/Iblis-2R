struct Range_140F469F0
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C

    Range_140F469F0() : pBase(nullptr), nCount(0), nStride(0) {}
    Range_140F469F0(char* p, int n, int s) : pBase(p), nCount(n), nStride(s) {}
};

// A field: its elements and the kind of their values.
struct Field_140F4A710
{
    Range_140F469F0 tRange;   // 0x00
    int nKind;              // 0x10

    Field_140F4A710 Slice(int nFirst, int nLast) const
    {
        Field_140F4A710 t = *this;
        t.tRange.pBase += (unsigned int)(t.tRange.nStride * nFirst);
        t.tRange.nCount = nLast - nFirst;
        return t;
    }
    Range_140F469F0 As(int nWanted) const
    {
        if (nKind == nWanted)
            return tRange;
        return Range_140F469F0();
    }
};

struct Context_140F4A710;

struct Output_140F469F0
{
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
    virtual void Slot14();
    virtual bool Write(const Range_140F469F0& tRange);   // 0x78
};

// Per-element callback for fields of kind 0x21: narrows the field to [nFirst, nLast) and writes it, or writes an
// empty range when the field is of another kind.
// 0x0000000140F469F0
bool sub_0000000140F469F0(Context_140F4A710* pContext, const Field_140F4A710* pField, int nFirst, int nLast, Output_140F469F0* pOutput)
{
    return pOutput->Write(pField->Slice(nFirst, nLast).As(0x21));
}
