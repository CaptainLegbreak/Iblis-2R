struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Grow_00000001401F2980;
void sub_00000001405F21A0(Grow_00000001401F2980* pArray, void* const& pValue);   // 0x00000001405F21A0

struct Array_1401A97E0;
void sub_00000001401A97E0(Array_1401A97E0* pThis, Array_1401A97E0* pOther);   // 0x00000001401A97E0

struct SmallVector_14088AF60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the inline slots are used
    unsigned long long aInline[32];         // 0x18

    SmallVector_14088AF60& operator=(SmallVector_14088AF60&& tOther)
    {
        if (this != &tOther)
        {
            if (nCapacity >= 0)
            {
                void* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
                pData = nullptr;
            }
            sub_00000001401A97E0(reinterpret_cast<Array_1401A97E0*>(this), reinterpret_cast<Array_1401A97E0*>(&tOther));
        }
        return *this;
    }
};
struct Element_14088AF60
{
    void* pKey;                             // 0x00
    SmallVector_14088AF60 tItems;           // 0x08

    Element_14088AF60& operator=(Element_14088AF60&& tOther)
    {
        pKey = tOther.pKey;
        tItems = static_cast<SmallVector_14088AF60&&>(tOther.tItems);
        return *this;
    }
};
struct Element_14088C010;
void sub_000000014088C010(Element_14088C010* pFirst, Element_14088C010* pLast);   // 0x000000014088C010

struct Vector_14088AF60
{
    Element_14088AF60* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Element_14088AF60* begin() { return pData; }
    Element_14088AF60* end() { return pData + nSize; }
    __forceinline void Erase(Element_14088AF60* pFirst, Element_14088AF60* const& pLast)
    { Element_14088AF60* v_pLast = pLast;
        if (pFirst != v_pLast)
        {
            Element_14088AF60* pEnd = end();
            for (; v_pLast != pEnd; ++pFirst, ++v_pLast)
                *pFirst = static_cast<Element_14088AF60&&>(*v_pLast);
            sub_000000014088C010(reinterpret_cast<Element_14088C010*>(pFirst), reinterpret_cast<Element_14088C010*>(end()));
            nSize = pFirst - pData;
        }
    }
};

struct Context_14088AF60
{
    Vector_14088AF60* pElements;            // 0x00
    Grow_00000001401F2980* pRemoved;        // 0x08
};

// Removes the elements that have no items and notes their keys.
// 0x000000014088AF60
void sub_000000014088AF60(Context_14088AF60* pContext)
{
    Vector_14088AF60* pElements = pContext->pElements;
    Grow_00000001401F2980* pRemoved = pContext->pRemoved;
    auto IsEmpty = [pRemoved](const Element_14088AF60& t) -> bool
    {
        if (t.tItems.nSize != 0)
            return false;
        sub_00000001405F21A0(pRemoved, t.pKey);
        return true;
    };
    Element_14088AF60* p = pElements->begin();
    Element_14088AF60* pLast = pElements->end();
    for (; p != pLast; ++p)
    {
        if (IsEmpty(*p))
        {
            for (Element_14088AF60* pNext = p + 1; pNext != pLast; ++pNext)
            {
                if (!IsEmpty(*pNext))
                    *p++ = static_cast<Element_14088AF60&&>(*pNext);
            }
            pElements->Erase(p, pLast);
            return;
        }
    }
}
