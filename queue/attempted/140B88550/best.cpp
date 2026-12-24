// RegisterResourceCallback: appends the callback to the resource name's callback list and, when the name is new to
// the second table, inserts it there; an empty callback is logged and refused.
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Element_C2D740
{
    unsigned long long word;
    char storage[32];
};
struct Array_C2D740{Element_C2D740*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_0000000140BB2850(Array_C2D740*p,unsigned long long required); // 0x0000000140BB2850
void sub_000000014007FF80(unsigned long long*,const unsigned long long*); // 0x000000014007FF80

struct Vector_140BB21B0;
struct Map_140BB21B0
{
    Vector_140BB21B0& operator[](const String_140C2E2D0& tKey);   // 0x0000000140BB21B0
};

struct Set_140B88550
{
    void* sub_0000000140BB2620(const String_140C2E2D0& tKey);   // 0x0000000140BB2620
};
struct InsertResult_140B88550
{
    void* pNode;
    bool bInserted;
};
struct Index_140B88550
{
    InsertResult_140B88550 sub_0000000140BB2350(const String_140C2E2D0& tKey);   // 0x0000000140BB2350
};

struct Resources_140B88550
{
    char pad000[0x50BA40];
    Set_140B88550 tKnown;                   // 0x50BA40
    char pad50BA41[0x50BA80 - 0x50BA41];
    Index_140B88550 tIndex;                 // 0x50BA80
    char pad50BA81[0x50BAA0 - 0x50BA81];
    Map_140BB21B0 tCallbacks;               // 0x50BAA0
};

inline bool IsEmpty_140B88550(const unsigned long long* pFunction)
{
    return (*pFunction & 1) && !(*pFunction & ~1ull);
}

inline void Push_140B88550(Array_C2D740* pArray, unsigned long long* pFunction)
{
    if (pArray->size == pArray->capacity)
        sub_0000000140BB2850(pArray, pArray->capacity + 1);
    Element_C2D740* pSlot = &pArray->data[pArray->size];
    pSlot->word = 1;
    sub_000000014007FF80(&pSlot->word, pFunction);
    ++pArray->size;
}

// 0x0000000140B88550
bool sub_0000000140B88550(const String_140C2E2D0& tName, unsigned long long* pCallback)
{
    Resources_140B88550* pResources = (Resources_140B88550*)sub_0000000140B8B7B0();
    if (IsEmpty_140B88550(pCallback))
    {
        sub_0000000140B57020("s_genericResourceHeader", 4, "<>", 0, "RegisterResourceCallback: No callback specified", tName.pData);
        return false;
    }
    Push_140B88550((Array_C2D740*)&pResources->tCallbacks[tName], pCallback);
    if (!pResources->tKnown.sub_0000000140BB2620(tName))
        pResources->tIndex.sub_0000000140BB2350(tName);
    return true;
}
