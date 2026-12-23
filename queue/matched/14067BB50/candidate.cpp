struct Color_14067BB50
{
    float r, g, b, a;
};
struct String_14067BB50
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[16];                           // 0x18
};
struct OptionalInt_140CD1830
{
    int nValue;                                 // 0x00
    bool bHasValue;                             // 0x04

    OptionalInt_140CD1830() : bHasValue(false) {}
};

struct Object
{
    unsigned char pad0[0x614];
    float f614;                                 // 0x614
    char pad618[4];
    Color_14067BB50 t61C;                       // 0x61C
    char pad62C[0xBC];
    int n6E8;                                   // 0x6E8
    int n6EC;                                   // 0x6EC
    int n6F0;                                   // 0x6F0
    int n6F4;                                   // 0x6F4
    char pad6F8[0x10];
    Color_14067BB50 t708;                       // 0x708
    char pad718[0x328];
    char aText[0x48];                           // 0xA40
    unsigned char nMode;                        // 0xA88
    int nA8C;                                   // 0xA8C
    int nA90;                                   // 0xA90
    int nA94;                                   // 0xA94
    int nA98;                                   // 0xA98
    int nA9C;                                   // 0xA9C
    int nAA0;                                   // 0xAA0
    int nAA4;                                   // 0xAA4
    int nAA8;                                   // 0xAA8
    String_14067BB50 sAB0;                      // 0xAB0
    String_14067BB50 sAD8;                      // 0xAD8
    Color_14067BB50 tB00;                       // 0xB00
};

void sub_000000014066DD50(Object* pObject, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird, const OptionalInt_140CD1830& tFourth);   // 0x000000014066DD50
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

inline void SetPad(Object* o, int a, int b) { o->n6F4 = b; o->n6F0 = a; }
struct Text { inline void Assign(const String_14067BB50& s) { ((String_140035890*)this)->assign(s.pData, s.nSize); } };
inline bool Empty(const String_14067BB50& s) { return s.nSize == 0; }
// Switches between the two looks: the frames, the text and the color of the chosen one.
// 0x000000014067BB50
void sub_000000014067BB50(Object* pObject, unsigned char nMode)
{
    pObject->nMode = nMode;
    pObject->n6E8 = nMode ? pObject->nA9C : pObject->nA8C;
    const int nOn = pObject->nAA0 >= 0 ? pObject->nAA0 : pObject->nA8C;
    const int nOff = pObject->nA90 >= 0 ? pObject->nA90 : pObject->nA9C;
    pObject->n6EC = nMode ? nOn : nOff;
    pObject->n6F4 = nMode ? pObject->nAA8 : pObject->nA98;
    pObject->n6F0 = nMode ? pObject->nAA4 : pObject->nA94;
    sub_000000014066DD50(pObject, pObject->n6E8, pObject->n6EC, OptionalInt_140CD1830(), OptionalInt_140CD1830());
    if (!pObject->nMode && !Empty(pObject->sAB0))
        ((Text*)pObject->aText)->Assign(pObject->sAB0);
    else if (pObject->nMode && !Empty(pObject->sAD8))
        ((Text*)pObject->aText)->Assign(pObject->sAD8);
    pObject->t61C = pObject->nMode ? pObject->tB00 : pObject->t708;
    pObject->f614 = pObject->nMode ? pObject->tB00.a : pObject->t708.a;
}
