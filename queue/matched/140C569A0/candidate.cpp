// Flips the global switch between an object's two stored settings triples and re-applies the one it now picks,
// passing the third value as a set optional and an empty optional.

extern int g_0000000141DD2398;    // 0x0000000141DD2398
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF

// An optional int laid out like the standard library's: the value, then the engaged flag.
struct OptionalInt_140C567B0
{
    int nValue;                                 // 0x00
    bool bHasValue;                             // 0x04

    OptionalInt_140C567B0() : bHasValue(false) {}
    OptionalInt_140C567B0(int nNew) : nValue(nNew), bHasValue(true) {}
};

struct Triple_140C567B0
{
    int nFirst;
    int nSecond;
    int nThird;
};

struct Object
{
    unsigned char pad0[0xA88];
    Triple_140C567B0 tMain;                     // 0xA88
    Triple_140C567B0 tAlternate;                // 0xA94
};
void sub_00000001405FE410(Object* pObject, int nFirst, int nSecond, const OptionalInt_140C567B0& tThird, const OptionalInt_140C567B0& tFourth);   // 0x00000001405FE410

// 0x0000000140C569A0
void sub_0000000140C569A0(Object* pObject)
{
    g_0000000141DCF2EF = 0;
    g_0000000141DD2398 = !g_0000000141DD2398;
    if (g_0000000141DD2398)
        sub_00000001405FE410(pObject, pObject->tAlternate.nFirst, pObject->tAlternate.nSecond, OptionalInt_140C567B0(pObject->tAlternate.nThird), OptionalInt_140C567B0());
    else
        sub_00000001405FE410(pObject, pObject->tMain.nFirst, pObject->tMain.nSecond, OptionalInt_140C567B0(pObject->tMain.nThird), OptionalInt_140C567B0());
}
