// Move assignment: copies the leading int, then if the arrays differ destroys this array's 40-byte elements, frees
// its owned storage and moves the other array in.
class Allocator_14053CE40
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_14053CE40* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Element_14053CE40
{
    char unk0x00[0x28];
};

struct Array_14053A380
{
    Element_14053CE40* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: storage not owned
};

void sub_00000001401B1C30(Element_14053CE40* pFirst, Element_14053CE40* pLast);   // 0x00000001401B1C30
// iblis: differs the element is only sized here (40 bytes); its fields are not used
void sub_000000014053A380(Array_14053A380* pThis, Array_14053A380* pFrom);   // 0x000000014053A380

struct Object_14053CE40
{
    int nValue;                             // 0x00
    Array_14053A380 tArray;                 // 0x08
};

// 0x000000014053CE40
Object_14053CE40* sub_000000014053CE40(Object_14053CE40* pThis, Object_14053CE40* pOther)
{
    Array_14053A380* pFrom = &pOther->tArray;
    pThis->nValue = pOther->nValue;
    Array_14053A380* pArray = &pThis->tArray;
    if (pArray != pFrom)
    {
        sub_00000001401B1C30(pArray->pData, pArray->pData + pArray->nSize);
        if (pArray->nCapacity >= 0)
        {
            void* pBlock = pArray->pData;
            sub_0000000140BB4BD0()->Free(pBlock);
            pArray->pData = nullptr;
        }
        sub_000000014053A380(pArray, pFrom);
    }
    return pThis;
}
