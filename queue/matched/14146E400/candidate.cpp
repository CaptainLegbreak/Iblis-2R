// iblis: std:c++17
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)
struct ProtoString_14132B2C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aInline[0x10];                         // 0x18
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// assigns from text and length
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Message_140BB0690;
struct Message_140BB7A90;
struct Object_14148D950;
struct Field_1412B90D0;
void sub_0000000140BB0690(Message_140BB0690* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB0690
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90
Object_14148D950* sub_00000001412B90D0(Field_1412B90D0* p);   // 0x00000001412B90D0

__forceinline ProtoString_14132B2C0* CreateString()
{
    void* const p = GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10);
    if (!p)
        return nullptr;
    return new (p) ProtoString_14132B2C0;
}
struct Tag_14148D790
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    ProtoString_14132B2C0* pName;               // 0x38
    ProtoString_14132B2C0* pValue;              // 0x40

    __forceinline void set_name(const ProtoString_14132B2C0& t) { sub_0000000140BB0690(reinterpret_cast<Message_140BB0690*>(this), &t); }
    __forceinline void set_value(const ProtoString_14132B2C0& t) { sub_0000000140BB7A90(reinterpret_cast<Message_140BB7A90*>(this), &t); }
    __forceinline void set_value(const char* sz)
    {
        aHasBits[0] |= 2;
        if (pValue == g_0000000141CFBD30)
            pValue = CreateString();
        ((String_1400357E0*)pValue)->assign(sz, *sz ? strlen(sz) : 0);
    }
};
struct Object_14148CB20
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    ProtoString_14132B2C0* pName;               // 0x38
    long long nTime;                            // 0x40
    double dValue;                              // 0x48
    int nKind;                                  // 0x50
    char a54[4];
    char aTags[0x18];                           // 0x58

    Object_14148CB20();   // 0x000000014148CB20
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    __forceinline void set_name(const ProtoString_14132B2C0& t) { sub_0000000140BB0690(reinterpret_cast<Message_140BB0690*>(this), &t); }
    __forceinline Tag_14148D790* add_tags() { return reinterpret_cast<Tag_14148D790*>(sub_00000001412B90D0(reinterpret_cast<Field_1412B90D0*>(aTags))); }
    __forceinline void set_kind(int n) { Has(4); nKind = n; }
    __forceinline void set_time(long long n) { Has(2); nTime = n; }
    __forceinline void set_value(double d) { Has(8); dValue = d; }
    __forceinline void Has(unsigned int n) { unsigned int* const p = &aHasBits[0]; *p |= n; }
};
__forceinline Object_14148CB20* CreateMetric()
{
    void* const p = GetAllocator()->Allocate(sizeof(Object_14148CB20), 0x10);
    if (!p)
        return nullptr;
    return new (p) Object_14148CB20;
}
struct Node_14146E400
{
    Node_14146E400* pParent;                    // 0x00
    Node_14146E400* pLeft;                      // 0x08
    Node_14146E400* pRight;                     // 0x10
    int nColor;                                 // 0x18
    ProtoString_14132B2C0 tKey;                 // 0x20
    ProtoString_14132B2C0 tValue;               // 0x48
};
__forceinline Node_14146E400* Next(Node_14146E400* x)
{
    if (x->pRight)
    {
        x = x->pRight;
        while (x->pLeft)
            x = x->pLeft;
        return x;
    }
    Node_14146E400* y = x->pParent;
    while (x == y->pRight)
    {
        x = y;
        y = y->pParent;
    }
    if (x->pRight != y)
        x = y;
    return x;
}
struct Iterator_14146E400
{
    Node_14146E400* pNode;

    __forceinline bool operator!=(const Iterator_14146E400& t) const { return pNode != t.pNode; }
    __forceinline Node_14146E400& operator*() const { return *pNode; }
    __forceinline Iterator_14146E400& operator++()
    {
        pNode = Next(pNode);
        return *this;
    }
};
struct Tags_14146E400
{
    Node_14146E400* pRoot;                      // 0x00
    Node_14146E400* pFirst;                     // 0x08
    Node_14146E400* pLast;                      // 0x10

    __forceinline Iterator_14146E400 begin() const { return { pFirst }; }
    __forceinline Iterator_14146E400 end() const { return { reinterpret_cast<Node_14146E400*>(const_cast<Tags_14146E400*>(this)) }; }
};
struct Clock_14146E400
{
    virtual void Slot0();
    virtual long long* Now(long long* pn);
};
struct ClockRef_14146E400 { Clock_14146E400* pObject; void* pRep; };
void Delete(void* p);
template <class T> struct Unique
{
    T* p;                                       // 0x00

    __forceinline explicit Unique(T* p) : p(p) {}
    Unique(const Unique& t);
    __forceinline T* operator->() const { return *&p; }
    __forceinline ~Unique() { if (p) Delete(p); }
};
__forceinline long long Milliseconds(const long long& n) { return n / 1000000; }
// The kind as the messages number it.
__forceinline int KindOf(int nKind)
{
    switch (nKind)
    {
    case 1: return 4;
    case 2: return 2;
    case 4: return 3;
    case 8: return 1;
    case 16: return 1;                          // a further kind with the same answer; which value it has isn't known
    }
    return 1;
}

// Makes the message for one measured value.
// 0x000000014146E400
Unique<Object_14148CB20> sub_000000014146E400(const ProtoString_14132B2C0& tName, const Tags_14146E400& tTags, long long nTime, double dValue, int nKind, const ClockRef_14146E400& tClock)
{
    Unique<Object_14148CB20> tMetric(CreateMetric());
    tMetric->set_name(tName);
    for (const Node_14146E400& t : tTags)
    {
        if (t.tKey.nSize == 0)
            continue;
        Tag_14148D790* const pTag = tMetric->add_tags();
        pTag->set_name(t.tKey);
        if (t.tValue.nSize == 0)
            pTag->set_value("true");
        else
            pTag->set_value(t.tValue);
    }
    tMetric->set_kind(KindOf(nKind));
    Object_14148CB20* const p = tMetric.p;
    if (nTime == 0)
    {
        long long n;
        nTime = Milliseconds(*tClock.pObject->Now(&n));
    }
    p->set_time(nTime);
    tMetric->set_value(dValue);
    return tMetric;
}
