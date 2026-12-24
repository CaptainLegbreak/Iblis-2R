struct Element_140943880
{
    int nType;                              // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    bool b14;                               // 0x14
};

// A growable array; the top bit of the capacity marks storage it does not own.
struct Array_140943880
{
    Element_140943880* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    unsigned long long Capacity() const { return nCapacity & 0x7FFFFFFFFFFFFFFFull; }
    bool Reserve(unsigned long long nNewCapacity, unsigned int nGranularity);   // 0x0000000140943E50

    bool PushBack(const Element_140943880& tValue)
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
    Element_140943880& Back() { return pData[nSize - 1]; }
};

struct Object_140943880
{
    char pad00[0xA8];
    Array_140943880 tElements;              // 0xA8
};

void Release(void* pItem);   // 0x000000014089C0D0
// iblis: differs the item to release is passed in rcx; the units that declare it without parameters only forward to it
bool sub_0000000140954FA0(Object_140943880* pThis, Element_140943880* pElement);   // 0x0000000140954FA0
void sub_0000000140955620(Object_140943880* pThis);   // 0x0000000140955620

struct Ref_140943880
{
    void* pItem;                            // 0x00

    ~Ref_140943880()
    {
        if (pItem)
            Release(pItem);
    }
};

// Adds an element of the given type and sets it up; an element that cannot be set up is taken out again.
// 0x0000000140943880
void sub_0000000140943880(Object_140943880* pThis, void** ppItem, int nType)
{
    Element_140943880 tElement;
    tElement.nType = nType;
    tElement.p08 = nullptr;
    tElement.n10 = 0xFFFFF;
    tElement.b14 = false;
    pThis->tElements.PushBack(tElement);
    if (!sub_0000000140954FA0(pThis, &pThis->tElements.Back()))
        sub_0000000140955620(pThis);
    if (*ppItem)
        Release(*ppItem);
}
