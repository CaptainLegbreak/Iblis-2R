// An optional int laid out like the standard library's: the value, then the engaged flag.
struct OptionalInt_140C567B0
{
    int nValue;                                 // 0x00
    bool bHasValue;                             // 0x04

    OptionalInt_140C567B0() : bHasValue(false) {}
    OptionalInt_140C567B0(int nNew) : nValue(nNew), bHasValue(true) {}
};

struct Object;
bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
void sub_00000001405FE410(Object* pObject, int nFirst, int nSecond, const OptionalInt_140C567B0& tThird, const OptionalInt_140C567B0& tFourth);   // 0x00000001405FE410

struct Object_140C7E720
{
    unsigned char pad0[0x9E0];
    unsigned long long aText[5];                // 0x9E0  string
    unsigned char pad0A08[0xA88 - 0xA08];
    const char* pMainText;                      // 0xA88
    unsigned long long nMainLength;             // 0xA90
    unsigned char pad0A98[0xAB0 - 0xA98];
    const char* pAlternateText;                 // 0xAB0
    unsigned long long nAlternateLength;        // 0xAB8
};

// Inlined: applies a pair of modes with no optional values.
__forceinline void ApplyModes_140C7E720(Object_140C7E720* pObject, int nFirst, int nSecond)
{
    sub_00000001405FE410((Object*)pObject, nFirst, nSecond, OptionalInt_140C567B0(), OptionalInt_140C567B0());
}

// Copies the main or, when setting 0x14 is on, the alternate text into the object's text, then applies the matching
// pair of modes with two empty optionals.
// 0x0000000140C7E720
void sub_0000000140C7E720(Object_140C7E720* pObject)
{
    if (sub_00000001400A03E0(0x14))
    {
        sub_00000001400648B0(pObject->aText, pObject->pAlternateText, pObject->nAlternateLength);
        ApplyModes_140C7E720(pObject, 2, 3);
    }
    else
    {
        sub_00000001400648B0(pObject->aText, pObject->pMainText, pObject->nMainLength);
        ApplyModes_140C7E720(pObject, 0, 1);
    }
}
