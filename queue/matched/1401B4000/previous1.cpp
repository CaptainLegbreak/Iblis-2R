struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Member_1401B2760
{
    char aData[0x18];
};
void sub_00000001401B2760(Member_1401B2760* pMember);   // 0x00000001401B2760

struct Vector_1401B4000
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};

struct Object_1401B4000
{
    void* pUnk00;                       // 0x00
    Member_1401B2760 tMember;           // 0x08
    Vector_1401B4000 tFirst;            // 0x20
    Vector_1401B4000 tSecond;           // 0x38
};

inline void Release_1401B4000(Vector_1401B4000* pVector)
{
    void* pStorage = pVector->pBegin;
    if (pStorage)
    {
        sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}

// Frees both vectors' storage (the one at 0x38 first), then releases the member at 0x08.
// 0x00000001401B4000
void sub_00000001401B4000(Object_1401B4000* pObject)
{
    Release_1401B4000(&pObject->tSecond);
    Release_1401B4000(&pObject->tFirst);
    sub_00000001401B2760(&pObject->tMember);
}
