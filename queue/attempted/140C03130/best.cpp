// RegisterResourceCallback: appends the callback to the resource name's callback list and, when the name is new to
// the second table, inserts it there; an empty callback is logged and refused.
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct String_140CA9E50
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
void sub_0000000140C2D740(Array_C2D740*p,unsigned long long required); // 0x0000000140C2D740
void sub_000000014008F8C0(unsigned long long*,const unsigned long long*); // 0x000000014008F8C0

struct Vector_140C2D0A0;
struct Map_140C2D0A0
{
    Vector_140C2D0A0& operator[](const String_140CA9E50& tKey);   // 0x0000000140C2D0A0
};

struct Set_140C03130
{
    void* sub_0000000140C2D510(const String_140CA9E50& tKey);   // 0x0000000140C2D510
};
struct InsertResult_140C03130
{
    void* pNode;
    bool bInserted;
};
struct Index_140C03130
{
    InsertResult_140C03130 sub_0000000140C2D240(const String_140CA9E50& tKey);   // 0x0000000140C2D240
};

struct Resources_140C03130
{
    char pad000[0x50BA40];
    Set_140C03130 tKnown;                   // 0x50BA40
    char pad50BA41[0x50BA80 - 0x50BA41];
    Index_140C03130 tIndex;                 // 0x50BA80
    char pad50BA81[0x50BAA0 - 0x50BA81];
    Map_140C2D0A0 tCallbacks;               // 0x50BAA0
};

inline bool IsEmpty_140C03130(const unsigned long long* pFunction)
{
    return (*pFunction & 1) && !(*pFunction & ~1ull);
}

inline void Push_140C03130(Array_C2D740* pArray, unsigned long long* pFunction)
{
    if (pArray->size == pArray->capacity)
        sub_0000000140C2D740(pArray, pArray->capacity + 1);
    Element_C2D740* pSlot = &pArray->data[pArray->size];
    pSlot->word = 1;
    sub_000000014008F8C0(&pSlot->word, pFunction);
    ++pArray->size;
}

// 0x0000000140C03130
bool sub_0000000140C03130(const String_140CA9E50& tName, unsigned long long* pCallback)
{
    Resources_140C03130* pResources = (Resources_140C03130*)sub_0000000140C062C0();
    if (IsEmpty_140C03130(pCallback))
    {
        sub_0000000140BD1C10("s_genericResourceHeader", 4, "<>", 0, "RegisterResourceCallback: No callback specified", tName.pData);
        return false;
    }
    Push_140C03130((Array_C2D740*)&pResources->tCallbacks[tName], pCallback);
    if (!pResources->tKnown.sub_0000000140C2D510(tName))
        pResources->tIndex.sub_0000000140C2D240(tName);
    return true;
}
