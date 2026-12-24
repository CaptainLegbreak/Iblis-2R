struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140588BA0
{
    char aData[0x20];
};

struct Vector_140588BA0
{
    Element_140588BA0* pBegin;
    Element_140588BA0* pEnd;
    Element_140588BA0* pCapacity;
};

// 0x0000000140588BA0
void sub_0000000140588BA0(Vector_140588BA0* v, Element_140588BA0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140588BA0*& first = v->pBegin;
    Element_140588BA0*& last = v->pEnd;
    Element_140588BA0*& end = v->pCapacity;
    Element_140588BA0* pOld = first;
    if (pOld)
        sub_000000014066C7B0()->Free(pOld);
    first = pNew;
    last = pNew + nSize;
    end = pNew + nCapacity;
}
