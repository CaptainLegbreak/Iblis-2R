struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    __forceinline String_140035890& operator=(const String_140035890& t) { return assign(t.pData, t.nSize); }
};
struct Value_140C05A70;
Value_140C05A70* sub_0000000140C05A70(Value_140C05A70* pDest, const Value_140C05A70* pSource);   // 0x0000000140C05A70
// iblis: differs an assignment: the place of the result there is the optional string it assigns to

// A plain value that may be missing.
template <class T> struct Optional_140C1A0A0
{
    T tValue;
    bool bSet;

    __forceinline Optional_140C1A0A0(const Optional_140C1A0A0& t) : bSet(t.bSet)
    {
        if (bSet)
            tValue = t.tValue;
    }
    __forceinline void Swap(Optional_140C1A0A0& t)
    {
        if (bSet && t.bSet)
        {
            const T tOld = tValue;
            tValue = t.tValue;
            t.tValue = tOld;
        }
        else if (bSet)
        {
            t.tValue = tValue;
            t.bSet = true;
            bSet = false;
        }
        else if (t.bSet)
        {
            tValue = t.tValue;
            bSet = true;
            t.bSet = false;
        }
    }
    __forceinline Optional_140C1A0A0& operator=(const Optional_140C1A0A0& t)
    {
        Optional_140C1A0A0 tTemp(t);
        tTemp.Swap(*this);
        return *this;
    }
};

// Not original: a buffer whose only store is dropped. The game's build has a dead temporary of its own here, in the first two home slots.
__forceinline void DroppedBuffer_140C1A0A0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}
struct Settings_140C1A0A0
{
    unsigned long long n00;                 // 0x00
    bool b08;                               // 0x08
    alignas(8) int n10;                     // 0x10
    String_140035890 s18;                   // 0x18
    String_140035890 s40;                   // 0x40
    Optional_140C1A0A0<unsigned long long> t68;   // 0x68
    char t78[0x30];                         // 0x78
    Optional_140C1A0A0<unsigned long long> tA8;   // 0xA8
    Optional_140C1A0A0<unsigned long long> tB8;   // 0xB8
    Optional_140C1A0A0<unsigned long long> tC8;   // 0xC8
    Optional_140C1A0A0<unsigned long long> tD8;   // 0xD8

    Settings_140C1A0A0& operator=(const Settings_140C1A0A0& t);
};

// Copy assignment.
// 0x0000000140C1A0A0
Settings_140C1A0A0& Settings_140C1A0A0::operator=(const Settings_140C1A0A0& t)
{
    n00 = t.n00;
    b08 = t.b08;
    n10 = t.n10;
    s18 = t.s18;
    s40 = t.s40;
    t68 = t.t68;
    DroppedBuffer_140C1A0A0(1);
    sub_0000000140C05A70((Value_140C05A70*)t78, (const Value_140C05A70*)t.t78);
    tA8 = t.tA8;
    tB8 = t.tB8;
    tC8 = t.tC8;
    tD8 = t.tD8;
    return *this;
}
