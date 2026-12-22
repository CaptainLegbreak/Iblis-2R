struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Grow_000000014008DE20;
void sub_000000014008D8A0(Grow_000000014008DE20* pArray, void* const& pValue);   // 0x000000014008D8A0

struct Array_1401EBDB0;
void sub_00000001401EBDB0(Array_1401EBDB0* pThis, Array_1401EBDB0* pOther);   // 0x00000001401EBDB0

struct SmallVector_1408FC350
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the inline slots are used
    unsigned long long aInline[32];         // 0x18

    SmallVector_1408FC350& operator=(SmallVector_1408FC350&& tOther)
    {
        if (this != &tOther)
        {
            if (nCapacity >= 0)
            {
                void* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
                pData = nullptr;
            }
            sub_00000001401EBDB0(reinterpret_cast<Array_1401EBDB0*>(this), reinterpret_cast<Array_1401EBDB0*>(&tOther));
        }
        return *this;
    }
};
struct Element_1408FC350
{
    void* pKey;                             // 0x00
    SmallVector_1408FC350 tItems;           // 0x08

    Element_1408FC350& operator=(Element_1408FC350&& tOther)
    {
        pKey = tOther.pKey;
        tItems = static_cast<SmallVector_1408FC350&&>(tOther.tItems);
        return *this;
    }
};
struct Element_1408FD400;
void sub_00000001408FD400(Element_1408FD400* pFirst, Element_1408FD400* pLast);   // 0x00000001408FD400

struct Vector_1408FC350
{
    Element_1408FC350* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Element_1408FC350* begin() { return pData; }
    Element_1408FC350* end() { return pData + nSize; }
    __forceinline void Erase(Element_1408FC350* pFirst, Element_1408FC350* const& pLast)
    { Element_1408FC350* v_pLast = pLast;
        if (pFirst != v_pLast)
        {
            Element_1408FC350* pEnd = end();
            for (; v_pLast != pEnd; ++pFirst, ++v_pLast)
                *pFirst = static_cast<Element_1408FC350&&>(*v_pLast);
            sub_00000001408FD400(reinterpret_cast<Element_1408FD400*>(pFirst), reinterpret_cast<Element_1408FD400*>(end()));
            nSize = pFirst - pData;
        }
    }
};

struct Context_1408FC350
{
    Vector_1408FC350* pElements;            // 0x00
    Grow_000000014008DE20* pRemoved;        // 0x08
};

// Removes the elements that have no items and notes their keys.
// 0x00000001408FC350
void sub_00000001408FC350(Context_1408FC350* pContext)
{
    Vector_1408FC350* pElements = pContext->pElements;
    Grow_000000014008DE20* pRemoved = pContext->pRemoved;
    auto IsEmpty = [pRemoved](const Element_1408FC350& t) -> bool
    {
        if (t.tItems.nSize != 0)
            return false;
        sub_000000014008D8A0(pRemoved, t.pKey);
        return true;
    };
    Element_1408FC350* p = pElements->begin();
    Element_1408FC350* pLast = pElements->end();
    for (; p != pLast; ++p)
    {
        if (IsEmpty(*p))
        {
            for (Element_1408FC350* pNext = p + 1; pNext != pLast; ++pNext)
            {
                if (!IsEmpty(*pNext))
                    *p++ = static_cast<Element_1408FC350&&>(*pNext);
            }
            pElements->Erase(p, pLast);
            return;
        }
    }
}
