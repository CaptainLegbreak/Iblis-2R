// iblis: std:c++17
struct Registry_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
Registry_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1405F79D0
{
    long long a[4];
};

struct Vector_1405F79D0
{
    Element_1405F79D0* pBegin;              // 0x00
    Element_1405F79D0* pEnd;                // 0x08
    Element_1405F79D0* pCapacity;           // 0x10
};
void sub_00000001405F79D0(Vector_1405F79D0* pVector, Element_1405F79D0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x00000001405F79D0
struct Vector_1405A2EB0;

struct Pool_140590370
{
    char unk0x00[0x20];
    char aIds[0x18];                        // 0x20  a vector of 4-byte ids (0x1405A2EB0 reserves it)
    Vector_1405F79D0 tEntries;              // 0x38
};
struct Registry_140590370
{
    Pool_140590370& Assure();   // 0x0000000140590370
};
void sub_00000001405A2EB0(Vector_1405A2EB0* self,unsigned long long count);   // 0x00000001405A2EB0

inline void Reserve_1408AFB60(Vector_1405F79D0* pVector, unsigned long long nCount)
{
    if (nCount > (unsigned long long)(pVector->pCapacity - pVector->pBegin))
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_1405F79D0* pNew = (Element_1405F79D0*)sub_00000001406DC3E0()->Allocate(nCount * sizeof(Element_1405F79D0), 8);
        Element_1405F79D0* pLast = pVector->pEnd;
        Element_1405F79D0* pDest = pNew;
        for (Element_1405F79D0* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            *pDest = *p;
        sub_00000001405F79D0(pVector, pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 entries in both of the pool's arrays.
// 0x00000001408AFB60
void sub_00000001408AFB60(void* pArg)
{
    Pool_140590370* pPool = (&((Registry_140590370*)pArg)->Assure());
    sub_00000001405A2EB0((Vector_1405A2EB0*)pPool->aIds, 0x400);
    Reserve_1408AFB60(&pPool->tEntries, 0x400);
}
