// Removes the element at an index by moving the last element into its place and dropping the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Resource_14094F860
{
    void Release();   // 0x000000014094F860
};
struct Resource_1408F7D90
{
    void Release();   // 0x00000001408F7D90
};

struct Element_1401B1CB0
{
    char pad0[0x10];
    char aBody[0x40 - 0x10];     // 0x10
    Resource_14094F860* pFirst;  // 0x40
    Resource_14094F860* pSecond; // 0x48
    Resource_1408F7D90* pThird;  // 0x50
    char pad58[0x70 - 0x58];
};

struct Material_1408F88A0
{
    long long aData[0x70 / 8];

    Material_1408F88A0(Material_1408F88A0&& tOther);   // 0x00000001408F88A0
};

struct Array_1401B05F0;
struct Owner;
struct Object_1401B0130;
struct Owner_1401B00A0;
struct Object_000000014054B4E0;

void sub_00000001401B05F0(Array_1401B05F0* pThis, Array_1401B05F0* pOther);   // 0x00000001401B05F0
Object_1401B0130* sub_00000001401B0130(Object_1401B0130* pThis, const Object_1401B0130* pOther);   // 0x00000001401B0130
void sub_00000001401B00A0(Owner_1401B00A0* pOwner);   // 0x00000001401B00A0
void sub_00000001401B1CB0(Element_1401B1CB0* pFirst, Element_1401B1CB0* pLast);   // 0x00000001401B1CB0
void sub_00000001408F8C90(Owner* pElement);   // 0x00000001408F8C90
void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0

struct List_1401AF6D0
{
    Element_1401B1CB0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

struct Entry_1401AF6D0
{
    float fValue;                           // 0x000
    Material_1408F88A0 tMaterial;           // 0x008
    List_1401AF6D0 tList;                   // 0x078
    Element_1401B1CB0 aInline[4];           // 0x090

    Entry_1401AF6D0(Entry_1401AF6D0&& t) : fValue(t.fValue), tMaterial(static_cast<Material_1408F88A0&&>(t.tMaterial))
    {
        tList.nCount = 0;
        tList.pData = aInline;
        tList.nCapacity = (long long)0x8000000000000004ull;
        sub_00000001401B05F0((Array_1401B05F0*)&tList, (Array_1401B05F0*)((const Array_1401B05F0*)&t.tList));
    }
    ~Entry_1401AF6D0()
    {
        sub_00000001401B1CB0(tList.pData, tList.pData + tList.nCount);
        if (tList.nCapacity >= 0)
        {
            void* pMemory = tList.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            tList.pData = nullptr;
        }
        Element_1401B1CB0* pElement = (Element_1401B1CB0*)&tMaterial;
        sub_00000001408F8C90((Owner*)pElement);
        if (pElement->pThird)
            pElement->pThird->Release();
        if (pElement->pSecond)
            pElement->pSecond->Release();
        if (pElement->pFirst)
            pElement->pFirst->Release();
        sub_000000014054B4E0((Object_000000014054B4E0*)pElement->aBody);
    }
};

struct Owner_1401AF6D0
{
    char unk0x00[0x38];
    Entry_1401AF6D0* pBegin;                // 0x38
    Entry_1401AF6D0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x00000001401AF6D0
void Owner_1401AF6D0::RemoveAt(unsigned long long nIndex)
{
    Entry_1401AF6D0 tLast(static_cast<Entry_1401AF6D0&&>(pEnd[-1]));
    sub_00000001401B0130((Object_1401B0130*)&pBegin[nIndex], (const Object_1401B0130*)&tLast);
    sub_00000001401B00A0((Owner_1401B00A0*)&pEnd[-1]);
    --pEnd;
}
