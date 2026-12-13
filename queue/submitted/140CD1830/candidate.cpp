// 0x0000000140CD1830  lane 2r-djd1
// Runs the object's update, then re-applies one of its two stored settings triples (the global
// switch picks the alternate one), passing the third value as a set optional and an empty optional.

extern int g_0000000141EC1670;    // 0x0000000141EC1670

// An optional int laid out like the standard library's: the value, then the engaged flag.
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
void sub_000000014066CD70(Object* pObject);   // 0x000000014066CD70
void sub_000000014066DD50(Object* pObject, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird, const OptionalInt_140CD1830& tFourth);   // 0x000000014066DD50

// 0x0000000140CD1830
void sub_0000000140CD1830(Object* pObject)
{
    sub_000000014066CD70(pObject);
    if (g_0000000141EC1670)
        sub_000000014066DD50(pObject, pObject->tAlternate.nFirst, pObject->tAlternate.nSecond, OptionalInt_140CD1830(pObject->tAlternate.nThird), OptionalInt_140CD1830());
    else
        sub_000000014066DD50(pObject, pObject->tMain.nFirst, pObject->tMain.nSecond, OptionalInt_140CD1830(pObject->tMain.nThird), OptionalInt_140CD1830());
}
