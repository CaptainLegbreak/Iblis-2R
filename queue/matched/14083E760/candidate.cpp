// iblis: std:c++17
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140588BA0
{
    long long a[4];
};

struct Vector_140588BA0
{
    Element_140588BA0* pBegin;              // 0x00
    Element_140588BA0* pEnd;                // 0x08
    Element_140588BA0* pCapacity;           // 0x10
};
void sub_0000000140588BA0(Vector_140588BA0* pVector, Element_140588BA0* pNew, unsigned long long nSize, unsigned long long nCapacity);   // 0x0000000140588BA0
struct Vector_140534580;

struct Pool_1405219A0
{
    char unk0x00[0x20];
    char aIds[0x18];                        // 0x20  a vector of 4-byte ids (0x140534580 reserves it)
    Vector_140588BA0 tEntries;              // 0x38
};
struct Registry_1405219A0
{
    Pool_1405219A0& Assure();   // 0x00000001405219A0
};
void sub_0000000140534580(Vector_140534580* self,unsigned long long count);   // 0x0000000140534580

inline void Reserve_14083E760(Vector_140588BA0* pVector, unsigned long long nCount)
{
    if (nCount > (unsigned long long)(pVector->pCapacity - pVector->pBegin))
    {
        unsigned long long nSize = pVector->pEnd - pVector->pBegin;
        Element_140588BA0* pNew = (Element_140588BA0*)sub_000000014066C7B0()->Allocate(nCount * sizeof(Element_140588BA0), 8);
        Element_140588BA0* pLast = pVector->pEnd;
        Element_140588BA0* pDest = pNew;
        for (Element_140588BA0* p = pVector->pBegin; p != pLast; ++p, ++pDest)
            *pDest = *p;
        sub_0000000140588BA0(pVector, pNew, nSize, nCount);
    }
}

// Reserves room for 0x400 entries in both of the pool's arrays.
// 0x000000014083E760
void sub_000000014083E760(void* pArg)
{
    Pool_1405219A0* pPool = (&((Registry_1405219A0*)pArg)->Assure());
    sub_0000000140534580((Vector_140534580*)pPool->aIds, 0x400);
    Reserve_14083E760(&pPool->tEntries, 0x400);
}
