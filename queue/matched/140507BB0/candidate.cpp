struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Entry_140510AA0
{
    unsigned int aValues[5];
};

struct Holder_14050E9E0;
struct Array_140510AA0;
void sub_0000000140510AA0(Array_140510AA0* pThis, Array_140510AA0* pOther);   // 0x0000000140510AA0
Array_140510AA0* sub_000000014050E9E0(Array_140510AA0* pThis, const Array_140510AA0* pOther);   // 0x000000014050E9E0

// An entry array with room for four entries in place, and a trailing value (0x70 bytes).
struct Element_140507BB0
{
    Entry_140510AA0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local storage
    Entry_140510AA0 aLocal[4];              // 0x18
    int nValue;                             // 0x68

    Element_140507BB0()
    {
        pData = aLocal;
        nSize = 0;
        nCapacity = (long long)0x8000000000000004ull;
    }
    Element_140507BB0(Element_140507BB0&& tOther) : Element_140507BB0()
    {
        sub_0000000140510AA0((Array_140510AA0*)this, (Array_140510AA0*)&tOther);
        nValue = tOther.nValue;
    }
    Element_140507BB0& operator=(Element_140507BB0&& tOther)
    {
        ((Holder_14050E9E0*)sub_000000014050E9E0((Array_140510AA0*)((Holder_14050E9E0*)this), (const Array_140510AA0*)((Holder_14050E9E0*)&tOther)));
        return *this;
    }
    ~Element_140507BB0()
    {
        if (nCapacity >= 0)
        {
            Entry_140510AA0* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};

struct List_140507BB0
{
    char pad0[0x38];
    Element_140507BB0* pBegin;              // 0x38
    Element_140507BB0* pEnd;                // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes an element by moving the last one into its place.
// 0x0000000140507BB0
void List_140507BB0::RemoveAt(unsigned long long nIndex)
{
    Element_140507BB0 tLast(static_cast<Element_140507BB0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Element_140507BB0&&>(tLast);
    pEnd[-1].~Element_140507BB0();
    --pEnd;
}
