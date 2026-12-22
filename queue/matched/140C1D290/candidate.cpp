// 0x0000000140C1D290  lane 2r-djd1
// Copy assignment of a small settings record whose last member is an optional integer.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct OptionalInt_140C1D290
{
    int nValue;      // +0x0C in the record
    bool bHas;       // +0x10
};

struct Record_140C1D290
{
    unsigned long long nId;          // +0x00
    bool bFirst;                     // +0x08
    bool bSecond;                    // +0x09
    OptionalInt_140C1D290 tValue;    // +0x0C

    Record_140C1D290& operator=(const Record_140C1D290& other);
};

// 0x0000000140C1D290
Record_140C1D290& Record_140C1D290::operator=(const Record_140C1D290& other)
{
    nId = other.nId;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    bFirst = other.bFirst;
    bSecond = other.bSecond;
    struct { OptionalInt_140C1D290 t; long long nPad; } tWide;
    OptionalInt_140C1D290& tCopy = tWide.t;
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
