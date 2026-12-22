struct Element_1409B64D0
{
    int nType;                              // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    bool b14;                               // 0x14
};

// A growable array; the top bit of the capacity marks storage it does not own.
struct Array_1409B64D0
{
    Element_1409B64D0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    unsigned long long Capacity() const { return nCapacity & 0x7FFFFFFFFFFFFFFFull; }
    bool Reserve(unsigned long long nNewCapacity, unsigned int nGranularity);   // 0x00000001409B6AA0

    bool PushBack(const Element_1409B64D0& tValue)
    {
        if (nSize == Capacity())
        {
            if (!Reserve(Capacity() + 1, 10) && !Reserve(Capacity() + 1, 1))
                return false;
        }
        pData[nSize] = tValue;
        ++nSize;
        return true;
    }
    Element_1409B64D0& Back() { return pData[nSize - 1]; }
};

struct Object_1409B64D0
{
    char pad00[0xA8];
    Array_1409B64D0 tElements;              // 0xA8
};

void sub_000000014090D6F0(void* pItem);   // 0x000000014090D6F0
// iblis: differs the item to release is passed in rcx; the units that declare it without parameters only forward to it
bool sub_00000001409C7BB0(Object_1409B64D0* pThis, Element_1409B64D0* pElement);   // 0x00000001409C7BB0
void sub_00000001409C8230(Object_1409B64D0* pThis);   // 0x00000001409C8230

struct Ref_1409B64D0
{
    void* pItem;                            // 0x00

    ~Ref_1409B64D0()
    {
        if (pItem)
            sub_000000014090D6F0(pItem);
    }
};

// Adds an element of the given type and sets it up; an element that cannot be set up is taken out again.
// 0x00000001409B64D0
void sub_00000001409B64D0(Object_1409B64D0* pThis, void** ppItem, int nType)
{
    Element_1409B64D0 tElement;
    tElement.nType = nType;
    tElement.p08 = nullptr;
    tElement.n10 = 0xFFFFF;
    tElement.b14 = false;
    pThis->tElements.PushBack(tElement);
    if (!sub_00000001409C7BB0(pThis, &pThis->tElements.Back()))
        sub_00000001409C8230(pThis);
    if (*ppItem)
        sub_000000014090D6F0(*ppItem);
}
