// Move assignment: copies the leading int, then if the arrays differ destroys this array's 40-byte elements, frees
// its owned storage and moves the other array in.
class Allocator_1404CE5A0
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_1404CE5A0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Element_1404CE5A0
{
    char unk0x00[0x28];
};

struct Array_1404CBAE0
{
    Element_1404CE5A0* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: storage not owned
};

void sub_00000001401742E0(Element_1404CE5A0* pFirst, Element_1404CE5A0* pLast);   // 0x00000001401742E0
// iblis: differs the element is only sized here (40 bytes); its fields are not used
void sub_00000001404CBAE0(Array_1404CBAE0* pThis, Array_1404CBAE0* pFrom);   // 0x00000001404CBAE0

struct Object_1404CE5A0
{
    int nValue;                             // 0x00
    Array_1404CBAE0 tArray;                 // 0x08
};

// 0x00000001404CE5A0
Object_1404CE5A0* sub_00000001404CE5A0(Object_1404CE5A0* pThis, Object_1404CE5A0* pOther)
{
    Array_1404CBAE0* pFrom = &pOther->tArray;
    pThis->nValue = pOther->nValue;
    Array_1404CBAE0* pArray = &pThis->tArray;
    if (pArray != pFrom)
    {
        sub_00000001401742E0(pArray->pData, pArray->pData + pArray->nSize);
        if (pArray->nCapacity >= 0)
        {
            void* pBlock = pArray->pData;
            sub_0000000140B3AC60()->Free(pBlock);
            pArray->pData = nullptr;
        }
        sub_00000001404CBAE0(pArray, pFrom);
    }
    return pThis;
}
