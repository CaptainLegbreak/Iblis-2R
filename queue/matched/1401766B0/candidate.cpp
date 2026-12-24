struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Vector_140174E10
{
    char aData[0x18];
};
void sub_0000000140174E10(Vector_140174E10* pVector);   // 0x0000000140174E10

struct Vector_1401766B0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};

struct Object_1401766B0
{
    void* pUnk00;                       // 0x00
    Vector_140174E10 tMember;           // 0x08
    Vector_1401766B0 tFirst;            // 0x20
    Vector_1401766B0 tSecond;           // 0x38
};

inline void Release_1401766B0(Vector_1401766B0* pVector)
{
    void* pStorage = pVector->pBegin;
    if (pStorage)
    {
        sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}

// Frees both vectors' storage (the one at 0x38 first), then releases the member at 0x08.
// 0x00000001401766B0
void sub_00000001401766B0(Object_1401766B0* pObject)
{
    Release_1401766B0(&pObject->tSecond);
    Release_1401766B0(&pObject->tFirst);
    sub_0000000140174E10(&pObject->tMember);
}
