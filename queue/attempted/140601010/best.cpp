extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned long long nSize);
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_00000001405FE8A0();   // 0x00000001405FE8A0
struct Object_1405F75A0
{
    void* pVtbl;                            // 0x000
    char pad008[0x28];
    Object_1405F75A0* pOwner;               // 0x030
    char pad038[0x1A];
    bool b52;                               // 0x052
    char pad053[0x35];                      // 0x053
};
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner);   // 0x00000001405F75A0
void* Control_14064A530(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401E1A40
extern void* g_0000000141652260[];   // 0x0000000141652260

struct TypedWidget_140601010
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
    char pad008[0x28];
    TypedWidget_140601010* pOwner;          // 0x030
};

// A list with room for 8 items inside; the top bit of its capacity marks storage that it does not own.
struct InlineList_140601010
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x200];                    // 0x18

    InlineList_140601010() : pData(aInline), nSize(0), nCapacity(0x8000000000000008ull) {}
};
struct BlzIntHashNode;
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzIntHashNode** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    BlzIntHashTable() : nBucketCount(8), ppBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f) {}
};
int* sub_00000001403D3EC0(BlzIntHashTable* pTable, const int* pKey);   // 0x00000001403D3EC0

struct Record_140601250
{
    int nId;                                // 0x00
    bool bFlag;                             // 0x04
    char pad08[0x28];

    Record_140601250();   // 0x0000000140601250
};
struct Text_140601010
{
    Object_1405F75A0 tBase;                 // 0x000
    char pad088[0x54];
    int nHorizontal;                        // 0x0DC
    int nVertical;                          // 0x0E0
    char pad0E4[0x14];
    bool bF8;                               // 0x0F8
    char pad0F9[0x137];
};
struct Panel_140601010
{
    Object_1405F75A0 tBase;                 // 0x000
    InlineList_140601010 tList;             // 0x088
    BlzIntHashTable tBindings;              // 0x2A0
    TypedWidget_140601010* pPanel;          // 0x2C0
    Text_140601010 tText;                   // 0x2C8
    char aRecords[0x180];                   // 0x4F8
    int n678;                               // 0x678
    bool b67C;                              // 0x67C
};

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
struct Initializer_140601010
{
    Initializer_140601010()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};
struct Registry_1406014D0;
extern Registry_1406014D0 g_0000000141E99E90;   // 0x0000000141E99E90
extern int g_PlayerIndex;   // 0x0000000141DD2314
// Non-original: an argument passed as a class of one member; only the order of the register loads depends on it.
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
int sub_0000000140135E60(Registry_1406014D0* pRegistry, int nGroup, Par_E<int> nValue);   // 0x0000000140135E60
// iblis: differs the owner is the registry this unit lays out

inline void* operator new(unsigned long long, void* p) { return p; }

inline Registry_1406014D0* GetBindings()
{
    static Initializer_140601010 s_tInit;
    return &g_0000000141E99E90;
}
inline TypedWidget_140601010* AsPanel(TypedWidget_140601010* pWidget)
{
    if (!pWidget)
        return nullptr;
    WidgetType* const pExpected = reinterpret_cast<WidgetType*>(sub_00000001405FE8A0());
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
    {
        if (pType == pExpected)
            return pWidget;
    }
    return nullptr;
}
inline TypedWidget_140601010* FindPanel(TypedWidget_140601010* pWidget)
{
    for (;; pWidget = pWidget->pOwner)
    {
        if (TypedWidget_140601010* const pPanel = AsPanel(pWidget))
            return pPanel;
    }
}

// Constructor of the panel that lists the bindings of a controller's 24 buttons.
// 0x0000000140601010
Panel_140601010* sub_0000000140601010(Panel_140601010* pThis, const char* szName, void* pOwner)
{
    sub_00000001405F75A0(&pThis->tBase, szName, pOwner);
    pThis->tBase.pVtbl = g_0000000141652260;
    new (&pThis->tList) InlineList_140601010;
    new (&pThis->tBindings) BlzIntHashTable;
    pThis->pPanel = nullptr;
    Control_14064A530(&pThis->tText, const_cast<char*>("Text"), pThis);
    memset(pThis->aRecords, 0, sizeof(pThis->aRecords));
    new (pThis->aRecords) Record_140601250[8];
    pThis->n678 = 0;
    pThis->b67C = false;
    pThis->pPanel = FindPanel(reinterpret_cast<TypedWidget_140601010*>(pThis->tBase.pOwner));
    pThis->tText.nHorizontal = 1;
    pThis->tText.nVertical = 1;
    pThis->tText.bF8 = true;
    pThis->tText.tBase.b52 = true;
    Registry_1406014D0* const pBindings = GetBindings();
    const int nPlayer = g_PlayerIndex;
    for (int i = 0; i < 24; ++i)
    {
        const int nKey = sub_0000000140135E60(pBindings, nPlayer, i);
        *sub_00000001403D3EC0(&pThis->tBindings, &nKey) = i;
    }
    return pThis;
}
