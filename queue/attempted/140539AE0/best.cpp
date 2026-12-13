// 0x0000000140539AE0  lane 2r-djd1
// Copy-assigns a record: three plain fields, then an optional 16-byte value (engaged flag at +0x20).

struct Vec2_140539AE0
{
    float fX;
    float fY;
};

struct Value_140539AE0
{
    float afData[4];
};

// An optional value laid out like the standard library's: the value, then the engaged flag.
struct OptionalValue_140539AE0
{
    union
    {
        char cDummy;
        Value_140539AE0 tValue;                 // 0x00
    };
    bool bHasValue;                             // 0x10

    void Reset()
    {
        if (bHasValue)
            bHasValue = false;
    }

    OptionalValue_140539AE0& operator=(const OptionalValue_140539AE0& tRight)
    {
        if (tRight.bHasValue)
        {
            if (bHasValue)
            {
                tValue = tRight.tValue;
            }
            else
            {
                tValue = tRight.tValue;
                bHasValue = true;
            }
        }
        else
        {
            Reset();
        }
        return *this;
    }
};

struct Record_140539AE0
{
    int nId;                                    // 0x00
    Vec2_140539AE0 tPos;                        // 0x04
    int nFlags;                                 // 0x0C
    OptionalValue_140539AE0 tOption;            // 0x10

    Record_140539AE0& operator=(const Record_140539AE0& tRight);
};

// 0x0000000140539AE0
Record_140539AE0& Record_140539AE0::operator=(const Record_140539AE0& tRight)
{
    nId = tRight.nId;
    tPos = tRight.tPos;
    nFlags = tRight.nFlags;
    tOption = tRight.tOption;
    return *this;
}
