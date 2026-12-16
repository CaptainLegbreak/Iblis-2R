struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1405F79D0
{
    char aData[0x20];
};

struct Vector_1405F79D0
{
    Element_1405F79D0* pBegin;
    Element_1405F79D0* pEnd;
    Element_1405F79D0* pCapacity;
};

// 0x00000001405F79D0
void sub_00000001405F79D0(Vector_1405F79D0* v, Element_1405F79D0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_1405F79D0*& first = v->pBegin;
    Element_1405F79D0*& last = v->pEnd;
    Element_1405F79D0*& end = v->pCapacity;
    Element_1405F79D0* pOld = first;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    first = pNew;
    last = pNew + nSize;
    end = pNew + nCapacity;
}
