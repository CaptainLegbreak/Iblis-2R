// Applies one of the object's two stored settings triples, with the second value repeated when the flag and global
// switch are both set.
extern int g_0000000141DD2398;    // 0x0000000141DD2398
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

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

// 0x0000000140C56AF0
void sub_0000000140C56AF0(Object* pObject, bool bFlag)
{
    bool bUseSecond = bFlag && g_0000000141DCF25F;
    int nAlternate = bFlag ? (g_0000000141DD2398 == 0) : g_0000000141DD2398;
    if (nAlternate)
    {
        int nThird = pObject->tAlternate.nThird;
        int nSecond = pObject->tAlternate.nSecond;
        int nFirst = bUseSecond ? nSecond : pObject->tAlternate.nFirst;
        sub_00000001405FE410(pObject, nFirst, nSecond, OptionalInt_140C567B0(nThird), OptionalInt_140C567B0());
    }
    else
    {
        int nThird = pObject->tMain.nThird;
        int nSecond = pObject->tMain.nSecond;
        int nFirst = bUseSecond ? nSecond : pObject->tMain.nFirst;
        sub_00000001405FE410(pObject, nFirst, nSecond, OptionalInt_140C567B0(nThird), OptionalInt_140C567B0());
    }
}
