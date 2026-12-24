// Removes the element at an index by moving the last element into its place and dropping the last one.
struct GlobalAllocator_140533C80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_140548770
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char pad_18[0x98 - 0x18];
};
void sub_0000000140548770(Element_140548770* pBegin, Element_140548770* pEnd);   // 0x0000000140548770

struct Array_140534510;
void sub_0000000140534D10(Array_140534510* pArray, Array_140534510* pOther);   // 0x0000000140534D10
Array_140534510* sub_0000000140534510(Array_140534510* pArray, Array_140534510* pOther);   // 0x0000000140534510
struct Pair_140533C80;
void sub_0000000140533C80(Pair_140533C80* pPair);   // 0x0000000140533C80

struct Array_140530AA0
{
    Element_140548770* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    Array_140530AA0(Array_140530AA0&& t) : pData(nullptr), nCount(0), nCapacity(0)
    {
        sub_0000000140534D10((Array_140534510*)this, (Array_140534510*)&t);
    }
    Array_140530AA0& operator=(Array_140530AA0&& t)
    {
        sub_0000000140534510((Array_140534510*)this, (Array_140534510*)&t);
        return *this;
    }
    ~Array_140530AA0()
    {
        Element_140548770* const pItems = pData;
        sub_0000000140548770(pItems, pItems + nCount);
        if (nCapacity >= 0)
        {
            if (pItems)
                reinterpret_cast<GlobalAllocator_140533C80*>(&g_0000000141C1DCD0)->Free(pItems);
        }
    }
};

struct Entry_140530AA0
{
    Array_140530AA0 tFirst;                 // 0x00
    Array_140530AA0 tSecond;                // 0x18

    Entry_140530AA0(Entry_140530AA0&& t) = default;
    Entry_140530AA0& operator=(Entry_140530AA0&& t) = default;
};

struct Owner_140530AA0
{
    char unk0x00[0x38];
    Entry_140530AA0* pBegin;                // 0x38
    Entry_140530AA0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x0000000140530AA0
void Owner_140530AA0::RemoveAt(unsigned long long nIndex)
{
    Entry_140530AA0 tLast(static_cast<Entry_140530AA0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_140530AA0&&>(tLast);
    sub_0000000140533C80((Pair_140533C80*)&pEnd[-1]);
    --pEnd;
}
