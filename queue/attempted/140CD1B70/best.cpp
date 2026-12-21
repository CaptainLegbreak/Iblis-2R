// Applies one of the object's two stored settings triples, with the second value repeated when the flag and global
// switch are both set.
extern int g_0000000141EC1670;    // 0x0000000141EC1670
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct OptionalInt_140CD1830
{
    int nValue;                                 // 0x00
    bool bHasValue;                             // 0x04

    OptionalInt_140CD1830() : bHasValue(false) {}
    OptionalInt_140CD1830(int nNew) : nValue(nNew), bHasValue(true) {}
};

struct Triple_140CD1830
{
    int nFirst;
    int nSecond;
    int nThird;
};

struct Object
{
    unsigned char pad0[0xA88];
    Triple_140CD1830 tMain;                     // 0xA88
    Triple_140CD1830 tAlternate;                // 0xA94
};
void sub_000000014066DD50(Object* pObject, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird, const OptionalInt_140CD1830& tFourth);   // 0x000000014066DD50

// 0x0000000140CD1B70
void sub_0000000140CD1B70(Object* pObject, bool bFlag)
{
    bool bUseSecond = bFlag && g_0000000141EBE4B7;
    int nAlternate = bFlag ? (g_0000000141EC1670 == 0) : g_0000000141EC1670;
    if (nAlternate)
    {
        int nThird = pObject->tAlternate.nThird;
        int nSecond = pObject->tAlternate.nSecond;
        int nFirst = bUseSecond ? nSecond : pObject->tAlternate.nFirst;
        sub_000000014066DD50(pObject, nFirst, nSecond, OptionalInt_140CD1830(nThird), OptionalInt_140CD1830());
    }
    else
    {
        int nThird = pObject->tMain.nThird;
        int nSecond = pObject->tMain.nSecond;
        int nFirst = bUseSecond ? nSecond : pObject->tMain.nFirst;
        sub_000000014066DD50(pObject, nFirst, nSecond, OptionalInt_140CD1830(nThird), OptionalInt_140CD1830());
    }
}
