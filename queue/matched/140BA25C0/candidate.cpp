// 0x0000000140BA25C0  lane 2r-djd1
// Copy assignment of a small settings record whose last member is an optional integer.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct OptionalInt_140BA25C0
{
    int nValue;      // +0x0C in the record
    bool bHas;       // +0x10
};

struct Record_140BA25C0
{
    unsigned long long nId;          // +0x00
    bool bFirst;                     // +0x08
    bool bSecond;                    // +0x09
    OptionalInt_140BA25C0 tValue;    // +0x0C

    Record_140BA25C0& operator=(const Record_140BA25C0& other);
};

// 0x0000000140BA25C0
Record_140BA25C0& Record_140BA25C0::operator=(const Record_140BA25C0& other)
{
    nId = other.nId;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    bFirst = other.bFirst;
    bSecond = other.bSecond;
    struct { OptionalInt_140BA25C0 t; long long nPad; } tWide;
    OptionalInt_140BA25C0& tCopy = tWide.t;
    tCopy.bHas = other.tValue.bHas;
    if (tCopy.bHas)
        tCopy.nValue = other.tValue.nValue;
    if (tCopy.bHas)
    {
        if (tValue.bHas)
        {
            tValue.nValue = tCopy.nValue;
            return *this;
        }
    }
    if (tCopy.bHas)
    {
        tValue.nValue = tCopy.nValue;
        tValue.bHas = true;
    }
    else if (tValue.bHas)
        tValue.bHas = false;
    return *this;
}
