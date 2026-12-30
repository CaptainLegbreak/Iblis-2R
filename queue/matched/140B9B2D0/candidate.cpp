class IAllocator_415AEB00
{
public:
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
template<class T> struct Optional_140B9B2D0
{
    T tValue;                               // 0x00
    bool bHas;                              // sizeof(T)

    Optional_140B9B2D0() : bHas(false) {}
    Optional_140B9B2D0(const T& t) : bHas(true) { tValue = t; }
};
struct OptionalString_140B9B2D0
{
    struct { char* pData; unsigned long long nSize; unsigned long long nCapacity; char a[16]; } tValue;                               // 0x00
    bool bHas;                              // 0x28

    OptionalString_140B9B2D0() : bHas(false) {}
    ~OptionalString_140B9B2D0()
    {
        if (bHas && (long long)((String_1400357E0*)this)->nCapacity >= 0)
        {
            char* const p = ((String_1400357E0*)this)->pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Kind_141C306F8
{
    int nKind;                              // 0x00
    String_1400357E0 tName;                 // 0x08
};
extern Kind_141C306F8 g_0000000141C306F8;   // 0x0000000141C306F8
typedef Optional_140B9B2D0<unsigned long long> OptionalId;
struct Notifications_140B9B4C0
{
    void sub_0000000140B9B4C0(const Kind_141C306F8& tKind, const OptionalId& tFirst, const OptionalString_140B9B2D0& tName,
        const OptionalId& tInvite, const OptionalId& tThird, const OptionalId& tFourth, const String_1400357E0& tText, bool bSilent);   // 0x0000000140B9B4C0
};

// Shows a message of someone, with the two numbers that say who it is, and no name.
// 0x0000000140B9B2D0
void sub_0000000140B9B2D0(Notifications_140B9B4C0* pNotifications, const Kind_141C306F8& tKind, unsigned long long nFirst, unsigned long long nSecond, unsigned long long nUnused5, unsigned long long nUnused6, const String_1400357E0& tText)
{
    // The one caller in the program leaves nUnused5 and nUnused6 out: the original has 0 in their place.
    pNotifications->sub_0000000140B9B4C0(tKind, OptionalId(nFirst), OptionalString_140B9B2D0(), OptionalId(nSecond), OptionalId(0), OptionalId(0), tText, false);
}
