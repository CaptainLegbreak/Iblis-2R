// Removes the element at an index by moving the last element into its place and dropping the last one.
struct GlobalAllocator_1405A25B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Element_1405B7240
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    char pad_18[0x98 - 0x18];
};
void sub_00000001405B7240(Element_1405B7240* pBegin, Element_1405B7240* pEnd);   // 0x00000001405B7240

struct Array_1405A2E40;
void sub_00000001405A3640(Array_1405A2E40* pArray, Array_1405A2E40* pOther);   // 0x00000001405A3640
Array_1405A2E40* sub_00000001405A2E40(Array_1405A2E40* pArray, Array_1405A2E40* pOther);   // 0x00000001405A2E40
struct Pair_1405A25B0;
void sub_00000001405A25B0(Pair_1405A25B0* pPair);   // 0x00000001405A25B0

struct Array_14059F3D0
{
    Element_1405B7240* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    Array_14059F3D0(Array_14059F3D0&& t) : pData(nullptr), nCount(0), nCapacity(0)
    {
        sub_00000001405A3640((Array_1405A2E40*)this, (Array_1405A2E40*)&t);
    }
    Array_14059F3D0& operator=(Array_14059F3D0&& t)
    {
        sub_00000001405A2E40((Array_1405A2E40*)this, (Array_1405A2E40*)&t);
        return *this;
    }
    ~Array_14059F3D0()
    {
        Element_1405B7240* const pItems = pData;
        sub_00000001405B7240(pItems, pItems + nCount);
        if (nCapacity >= 0)
        {
            if (pItems)
                reinterpret_cast<GlobalAllocator_1405A25B0*>(&g_0000000141D0CEA0)->Free(pItems);
        }
    }
};

struct Entry_14059F3D0
{
    Array_14059F3D0 tFirst;                 // 0x00
    Array_14059F3D0 tSecond;                // 0x18

    Entry_14059F3D0(Entry_14059F3D0&& t) = default;
    Entry_14059F3D0& operator=(Entry_14059F3D0&& t) = default;
};

struct Owner_14059F3D0
{
    char unk0x00[0x38];
    Entry_14059F3D0* pBegin;                // 0x38
    Entry_14059F3D0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014059F3D0
void Owner_14059F3D0::RemoveAt(unsigned long long nIndex)
{
    Entry_14059F3D0 tLast(static_cast<Entry_14059F3D0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_14059F3D0&&>(tLast);
    sub_00000001405A25B0((Pair_1405A25B0*)&pEnd[-1]);
    --pEnd;
}
