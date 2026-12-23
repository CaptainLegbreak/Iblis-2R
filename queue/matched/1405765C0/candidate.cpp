struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Entry_14057F4B0
{
    unsigned int aValues[5];
};

struct Holder_14057D3F0;
struct Array_14057F4B0;
void sub_000000014057F4B0(Array_14057F4B0* pThis, Array_14057F4B0* pOther);   // 0x000000014057F4B0
Array_14057F4B0* sub_000000014057D3F0(Array_14057F4B0* pThis, const Array_14057F4B0* pOther);   // 0x000000014057D3F0

// An entry array with room for four entries in place, and a trailing value (0x70 bytes).
struct Element_1405765C0
{
    Entry_14057F4B0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local storage
    Entry_14057F4B0 aLocal[4];              // 0x18
    int nValue;                             // 0x68

    Element_1405765C0()
    {
        pData = aLocal;
        nSize = 0;
        nCapacity = (long long)0x8000000000000004ull;
    }
    Element_1405765C0(Element_1405765C0&& tOther) : Element_1405765C0()
    {
        sub_000000014057F4B0((Array_14057F4B0*)this, (Array_14057F4B0*)&tOther);
        nValue = tOther.nValue;
    }
    Element_1405765C0& operator=(Element_1405765C0&& tOther)
    {
        ((Holder_14057D3F0*)sub_000000014057D3F0((Array_14057F4B0*)((Holder_14057D3F0*)this), (const Array_14057F4B0*)((Holder_14057D3F0*)&tOther)));
        return *this;
    }
    ~Element_1405765C0()
    {
        if (nCapacity >= 0)
        {
            Entry_14057F4B0* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};

struct List_1405765C0
{
    char pad0[0x38];
    Element_1405765C0* pBegin;              // 0x38
    Element_1405765C0* pEnd;                // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes an element by moving the last one into its place.
// 0x00000001405765C0
void List_1405765C0::RemoveAt(unsigned long long nIndex)
{
    Element_1405765C0 tLast(static_cast<Element_1405765C0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Element_1405765C0&&>(tLast);
    pEnd[-1].~Element_1405765C0();
    --pEnd;
}
