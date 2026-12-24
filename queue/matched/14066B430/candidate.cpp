struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Range_14066B430
{
    void* pFirst;
    void* pLast;
    void* pEnd;
};

struct Entry_14066C410;
struct Vector_14066C410
{
    Entry_14066C410* pBegin;
    Entry_14066C410* pEnd;
    Entry_14066C410* pCapacity;
};

struct Element_14066C480;
struct Vector_14066C480
{
    Element_14066C480* pBegin;
    Element_14066C480* pEnd;
    Element_14066C480* pCapacity;
};

struct Object_14066B430
{
    Range_14066B430 tFirst;
    Vector_14066C480 tSecond;
    Range_14066B430 tThird;
    Vector_14066C410 tFourth;
};

void sub_000000014066C410(Vector_14066C410* pRange);   // 0x000000014066C410
void sub_000000014066C480(Vector_14066C480* pRange);   // 0x000000014066C480
void sub_00000001401743D0(void* pFirst, void* pLast);   // 0x00000001401743D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x000000014066B430
void sub_000000014066B430_Destroy(Object_14066B430* pObject)
{
    sub_000000014066C410(&pObject->tFourth);
    if (void* p = pObject->tThird.pFirst)
    {
        sub_000000014066C7B0()->Free(p);
        pObject->tThird.pFirst = nullptr;
        pObject->tThird.pLast = nullptr;
        pObject->tThird.pEnd = nullptr;
    }
    sub_000000014066C480(&pObject->tSecond);
    if (pObject->tFirst.pFirst)
    {
        sub_00000001401743D0(pObject->tFirst.pFirst, pObject->tFirst.pLast);
        if (void* p = pObject->tFirst.pFirst)
            sub_000000014066C7B0()->Free(p);
        pObject->tFirst.pFirst = nullptr;
        pObject->tFirst.pLast = nullptr;
        pObject->tFirst.pEnd = nullptr;
    }
}
