// iblis: std:c++17
// std::rotate for the slots of a ring buffer of protobuf messages.
// non-original: keeps the test's result in a local of its own; it decides which registers the rest gets
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
extern const char g_00000001417A6FB8[];   // 0x00000001417A6FB8
struct Message_0000000140D7D160
{
    void MergeFrom(const Message_0000000140D7D160& from);   // 0x0000000140D7D160
};
struct Message_140D7B3B0;
void sub_0000000140D7B3B0(Message_140D7B3B0* pThis);   // 0x0000000140D7B3B0

struct Clearable_140C94EC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};
struct Msg_140C94EC0
{
    const void* pVtbl;                      // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    void* n18; void* n20; void* n28; void* n30; void* n38;
    bool n40, n41, n42;
    int n44; unsigned long long n48; float a50[8];
    unsigned long long n70, n78, n80, n88, n90; unsigned int n98, n9C; int nA0;

    Msg_140C94EC0(const Msg_140C94EC0& from)
    {
        pVtbl = g_00000001417A6FB8;
        n08 = 0;
        n10 = 0;
        n18 = 0;
        n20 = 0;
        n28 = 0;
        n30 = 0;
        n38 = 0;
        n40 = 0;
        n41 = 0;
        n42 = 0;
        n48 = 0;
        n44 = 0;
        for (int i = 0; i < 8; ++i)
            a50[i] = 0.0f;
        n70 = 0;
        n78 = 0;
        n80 = 0;
        n88 = 0;
        n90 = 0;
        n98 = 0;
        n9C = 0;
        nA0 = 0;
        ((Message_0000000140D7D160*)this)->MergeFrom((const Message_0000000140D7D160&)from);
    }
    Msg_140C94EC0& operator=(const Msg_140C94EC0& from)
    {
        if (&from != this)
        {
            ((Clearable_140C94EC0*)this)->Clear();
            ((Message_0000000140D7D160*)this)->MergeFrom((const Message_0000000140D7D160&)from);
        }
        return *this;
    }
    ~Msg_140C94EC0()
    {
        sub_0000000140D7B3B0((Message_140D7B3B0*)this);
    }
};
struct Element_140C94EC0
{
    Msg_140C94EC0 tMessage;                 // 0x00
    int nInUse;                             // 0xA8
};

inline void Swap(Element_140C94EC0& a, Element_140C94EC0& b)
{
    Element_140C94EC0 tTemp(a);
    int nState = tTemp.nInUse;
    a = b;
    if (&tTemp.tMessage != &b.tMessage)
    {
        ((Clearable_140C94EC0*)&b.tMessage)->Clear();
        ((Message_0000000140D7D160*)&b.tMessage)->MergeFrom((const Message_0000000140D7D160&)tTemp.tMessage);
        nState = tTemp.nInUse;
    }
    b.nInUse = nState;
}

// 0x0000000140C94EC0
Element_140C94EC0* sub_0000000140C94EC0(Element_140C94EC0* pFirst, Element_140C94EC0* pMiddle, Element_140C94EC0* pLast)
{
    Element_140C94EC0* const pResult = pFirst + (pLast - pMiddle);
    if (pFirst != pMiddle && pMiddle != pLast)
    {
        for (Element_140C94EC0* pNext = pMiddle;;)
        {
            Swap(*pFirst, *pNext);
            if (Hold5(++pFirst == pMiddle))
            {
                if (++pNext == pLast)
                    break;
                pMiddle = pNext;
            }
            else if (++pNext == pLast)
                pNext = pMiddle;
        }
    }
    return pResult;
}
