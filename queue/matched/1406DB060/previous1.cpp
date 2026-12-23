struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Range_1406DB060
{
    void* pFirst;
    void* pLast;
    void* pEnd;
};

struct Entry_1406DC040;
struct Vector_1406DC040
{
    Entry_1406DC040* pBegin;
    Entry_1406DC040* pEnd;
    Entry_1406DC040* pCapacity;
};

struct Element_1406DC0B0;
struct Vector_1406DC0B0
{
    Element_1406DC0B0* pBegin;
    Element_1406DC0B0* pEnd;
    Element_1406DC0B0* pCapacity;
};

struct Object_1406DB060
{
    Range_1406DB060 tFirst;
    Vector_1406DC0B0 tSecond;
    Range_1406DB060 tThird;
    Vector_1406DC040 tFourth;
};

void sub_00000001406DC040(Vector_1406DC040* pRange);   // 0x00000001406DC040
void sub_00000001406DC0B0(Vector_1406DC0B0* pRange);   // 0x00000001406DC0B0
void sub_00000001401B1D20(void* pFirst, void* pLast);   // 0x00000001401B1D20
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x00000001406DB060
void sub_00000001406DB060_Destroy(Object_1406DB060* pObject)
{
    sub_00000001406DC040(&pObject->tFourth);
    if (void* p = pObject->tThird.pFirst)
    {
        sub_00000001406DC3E0()->Free(p);
        pObject->tThird.pFirst = nullptr;
        pObject->tThird.pLast = nullptr;
        pObject->tThird.pEnd = nullptr;
    }
    sub_00000001406DC0B0(&pObject->tSecond);
    if (pObject->tFirst.pFirst)
    {
        sub_00000001401B1D20(pObject->tFirst.pFirst, pObject->tFirst.pLast);
        if (void* p = pObject->tFirst.pFirst)
            sub_00000001406DC3E0()->Free(p);
        pObject->tFirst.pFirst = nullptr;
        pObject->tFirst.pLast = nullptr;
        pObject->tFirst.pEnd = nullptr;
    }
}
