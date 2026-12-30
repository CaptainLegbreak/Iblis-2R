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
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
struct ProtoString_14132B2C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aInline[0x10];                         // 0x18
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

    ProtoString_14132B2C0() : nSize(0)
    {
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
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
extern const char g_0000000141734000[];   // 0x0000000141734000
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
// A repeated field of messages.
struct Repeated
{
    void** ppElements;                          // 0x00
    int nCurrent;                               // 0x08
    int nAllocated;                             // 0x0c
    int nTotal;                                 // 0x10

    __forceinline Repeated() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
};
// A set of measured values with what they have in common.
struct Set_141480210
{
    const void* pVtbl;                          // 0x00
    ProtoString_14132B2C0 tUnknown;             // 0x08
    unsigned int aHasBits[1];                   // 0x30
    int nCachedSize;                            // 0x34
    Repeated tMetrics;                          // 0x38
    long long nTime;                            // 0x50
    Repeated tTags;                             // 0x58
    int nKind;                                  // 0x70

    __forceinline Set_141480210() : pVtbl(g_0000000141734000)
    {
        
        aHasBits[0] = 0;
        nCachedSize = 0;
        nTime = 0;
        nKind = 0;
    }
    __forceinline Tag_14148D790* add_tags() { return reinterpret_cast<Tag_14148D790*>(sub_00000001412B90D0(reinterpret_cast<Field_1412B90D0*>(&tTags))); }
    __forceinline void set_kind(int n) { Has(8); nKind = n; }
    __forceinline void Has(unsigned int n) { unsigned int* const p = &aHasBits[0]; *p |= n; }
};
struct RefCount_141480210
{
    const void* pVtbl;                          // 0x00
    int nUses;                                  // 0x08
    int nWeaks;                                 // 0x0c

    __forceinline RefCount_141480210(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
};
// The control block with the object in place.
struct Control_141480210 : RefCount_141480210
{
    Set_141480210 tObject;                      // 0x10

    __forceinline Control_141480210() : RefCount_141480210(g_0000000141645AF8) {}
};
template <class T> __forceinline void Exchange(T& a, T& b) { T const t = a; a = b; b = t; }
struct Shared_141480210
{
    Set_141480210* pObject;                     // 0x00
    RefCount_141480210* pRep;                   // 0x08

    __forceinline explicit Shared_141480210(Control_141480210* p)
    {
        Control_141480210* pNew = p;
        Exchange(reinterpret_cast<Control_141480210*&>(pRep), pNew);
        pObject = &p->tObject;
    }
    Shared_141480210(const Shared_141480210& t);
    __forceinline Set_141480210* operator->() const { return pObject; }
    __forceinline Set_141480210& operator*() const { return *pObject; }
};
__forceinline Control_141480210* CreateSet()
{
    void* const p = GetAllocator()->Allocate(sizeof(Control_141480210), 0x10);
    if (!p)
        return nullptr;
    return new (p) Control_141480210;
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
// Makes the message for a set of values: its kind and the tags they share.
// 0x0000000141480210
Shared_141480210 sub_0000000141480210(const Tags_14146E400& tTags, int nKind)
{
    Shared_141480210 tSet(CreateSet());
    tSet->set_kind(nKind);
    for (const Node_14146E400& t : tTags)
    {
        if (t.tKey.nSize == 0)
            continue;
        Tag_14148D790* const pTag = tSet->add_tags();
        pTag->set_name(t.tKey);
        if (t.tValue.nSize == 0)
            pTag->set_value("true");
        else
            pTag->set_value(t.tValue);
    }
    return tSet;
}
