// Swaps two elements of the pool through a temporary.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Resource_1408DDF30
{
    void Release();   // 0x00000001408DDF30
};
struct Resource_1408869A0
{
    void Release();   // 0x00000001408869A0
};

struct Element_140174360
{
    char pad0[0x10];
    char aBody[0x40 - 0x10];     // 0x10
    Resource_1408DDF30* pFirst;  // 0x40
    Resource_1408DDF30* pSecond; // 0x48
    Resource_1408869A0* pThird;  // 0x50
    char pad58[0x70 - 0x58];
};

struct Material_1408874B0
{
    long long aData[0x70 / 8];

    Material_1408874B0(Material_1408874B0&& tOther);   // 0x00000001408874B0
};

struct Array_1401727E0;
struct Owner;
struct Object_1401727E0;
struct Owner_140172750;
struct Object_00000001404DCC80;
struct Material_140887650
{
    long long aData[0x70 / 8];

    Material_140887650& operator=(Material_140887650&& tOther);   // 0x0000000140887650
};

struct Array_140172CA0;
void sub_0000000140172CA0(Array_140172CA0* pThis, Array_140172CA0* pOther);   // 0x0000000140172CA0
Object_1401727E0* sub_00000001401727E0(Object_1401727E0* pThis, const Object_1401727E0* pOther);   // 0x00000001401727E0
void sub_0000000140172750(Owner_140172750* pOwner);   // 0x0000000140172750
void sub_0000000140174360(Owner* pFirst, Owner* pLast);   // 0x0000000140174360
void sub_00000001408878A0(Owner* pElement);   // 0x00000001408878A0
void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80

struct List_140171EF0
{
    Element_140174360* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    List_140171EF0& operator=(List_140171EF0&& t)
    {
        if (this != &t)
        {
            sub_0000000140174360((Owner*)pData, (Owner*)(pData + nCount));
            if (nCapacity >= 0)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
                pData = nullptr;
            }
            sub_0000000140172CA0((Array_140172CA0*)this, (Array_140172CA0*)&t);
        }
        return *this;
    }
};

struct Entry_140171EF0
{
    float fValue;                           // 0x000
    Material_1408874B0 tMaterial;           // 0x008
    List_140171EF0 tList;                   // 0x078
    Element_140174360 aInline[4];           // 0x090

    Entry_140171EF0(Entry_140171EF0&& t) : fValue(t.fValue), tMaterial(static_cast<Material_1408874B0&&>(t.tMaterial))
    {
        tList.nCount = 0;
        tList.pData = aInline;
        tList.nCapacity = (long long)0x8000000000000004ull;
        sub_0000000140172CA0((Array_140172CA0*)&tList, (Array_140172CA0*)&t.tList);
    }
    Entry_140171EF0& operator=(Entry_140171EF0&& t)
    {
        fValue = t.fValue;
        (Material_140887650&)tMaterial = static_cast<Material_140887650&&>((Material_140887650&)t.tMaterial);
        tList = static_cast<List_140171EF0&&>(t.tList);
        return *this;
    }
    ~Entry_140171EF0()
    {
        sub_0000000140174360((Owner*)tList.pData, (Owner*)(tList.pData + tList.nCount));
        if (tList.nCapacity >= 0)
        {
            void* pMemory = tList.pData;
            sub_0000000140B3AC60()->Free(pMemory);
            tList.pData = nullptr;
        }
        Element_140174360* pElement = (Element_140174360*)&tMaterial;
        sub_00000001408878A0((Owner*)pElement);
        if (pElement->pThird)
            pElement->pThird->Release();
        if (pElement->pSecond)
            pElement->pSecond->Release();
        if (pElement->pFirst)
            pElement->pFirst->Release();
        sub_00000001404DCC80((Object_00000001404DCC80*)pElement->aBody);
    }
};

struct Pool_140171EF0
{
    char unk0x00[0x38];
    Entry_140171EF0* pElements;             // 0x38
};

// 0x0000000140171EF0
void sub_0000000140171EF0(Pool_140171EF0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Entry_140171EF0& tA = pPool->pElements[nIndexA];
    Entry_140171EF0& tB = pPool->pElements[nIndexB];
    Entry_140171EF0 tTmp(static_cast<Entry_140171EF0&&>(tA));
    sub_00000001401727E0((Object_1401727E0*)&tA, (const Object_1401727E0*)&tB);
    tB = static_cast<Entry_140171EF0&&>(tTmp);
}
