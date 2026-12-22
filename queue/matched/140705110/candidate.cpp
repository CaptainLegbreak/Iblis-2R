// Move assignment: moves the base part, then destroys this array's 24-byte elements, frees its owned storage, moves
// the other array in and copies the trailing flag.
class Allocator_140705110
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_140705110* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Element_140705110
{
    char unk0x00[0x18];
};

struct Array_140705110
{
    Element_140705110* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: storage not owned
};

void sub_00000001405381C0(Element_140705110* pFirst, Element_140705110* pLast);   // 0x00000001405381C0
// iblis: differs the element is only sized here (24 bytes); its fields are not used
void Part_140705590(Array_140705110* pTo, Array_140705110* pFrom);   // 0x0000000140705870
// iblis: differs this unit's own view of the types; same registers and sizes

struct List_140705110
{
    Array_140705110 tArray;                 // 0x00
    bool bFlag;                             // 0x18
};

struct Object_140705110
{
    char unk0x00[0xB8];
    List_140705110 tList;                   // 0xB8
};

struct String_140088E90
{
    void* MoveFrom(void* pFrom);   // 0x0000000140088E90
};

inline void Move_140705110(List_140705110* pList, List_140705110* pFrom)
{
    Array_140705110* pArray = &pList->tArray;
    sub_00000001405381C0(pArray->pData, pArray->pData + pArray->nSize);
    if (pArray->nCapacity >= 0)
    {
        void* pBlock = pArray->pData;
        sub_0000000140BB4BD0()->Free(pBlock);
        pArray->pData = nullptr;
    }
    Part_140705590(pArray, &pFrom->tArray);
    pList->bFlag = pFrom->bFlag;
}

// 0x0000000140705110
Object_140705110* sub_0000000140705110(Object_140705110* pThis, Object_140705110* pOther)
{
    ((String_140088E90*)pThis)->MoveFrom(pOther);
    Move_140705110(&pThis->tList, &pOther->tList);
    return pThis;
}
