// Move assignment: moves the base part, then destroys this array's 24-byte elements, frees its owned storage, moves
// the other array in and copies the trailing flag.
class Allocator_1406954C0
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_1406954C0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Element_1406954C0
{
    char unk0x00[0x18];
};

struct Array_1406954C0
{
    Element_1406954C0* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: storage not owned
};

void sub_00000001404C9920(Element_1406954C0* pFirst, Element_1406954C0* pLast);   // 0x00000001404C9920
// iblis: differs the element is only sized here (24 bytes); its fields are not used
void Part_140695940(Array_1406954C0* pTo, Array_1406954C0* pFrom);   // 0x0000000140695C20
// iblis: differs this unit's own view of the types; same registers and sizes

struct List_1406954C0
{
    Array_1406954C0 tArray;                 // 0x00
    bool bFlag;                             // 0x18
};

struct Object_1406954C0
{
    char unk0x00[0xB8];
    List_1406954C0 tList;                   // 0xB8
};

struct String_14007A040
{
    void* MoveFrom(void* pFrom);   // 0x000000014007A040
};

inline void Move_1406954C0(List_1406954C0* pList, List_1406954C0* pFrom)
{
    Array_1406954C0* pArray = &pList->tArray;
    sub_00000001404C9920(pArray->pData, pArray->pData + pArray->nSize);
    if (pArray->nCapacity >= 0)
    {
        void* pBlock = pArray->pData;
        sub_0000000140B3AC60()->Free(pBlock);
        pArray->pData = nullptr;
    }
    Part_140695940(pArray, &pFrom->tArray);
    pList->bFlag = pFrom->bFlag;
}

// 0x00000001406954C0
Object_1406954C0* sub_00000001406954C0(Object_1406954C0* pThis, Object_1406954C0* pOther)
{
    ((String_14007A040*)pThis)->MoveFrom(pOther);
    Move_1406954C0(&pThis->tList, &pOther->tList);
    return pThis;
}
