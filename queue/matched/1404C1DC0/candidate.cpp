struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1401742E0
{
    char aData[0x28];
};

struct Array_141523130
{
    Element_1401742E0* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001401742E0(Element_1401742E0* pBegin, Element_1401742E0* pEnd);   // 0x00000001401742E0

struct Owner_1404C5080
{
    char aData[0xC8];
};
void sub_00000001404C5080(Owner_1404C5080* pOwner);   // 0x00000001404C5080

extern const void* const g_0000000141576E20;   // 0x0000000141576E20

struct Object_1404C1DC0
{
    void* pUnk00;                           // 0x000
    void const* nFirst;                    // 0x008
    void const* nSecond;                   // 0x010
    char unk0x018[0x20];                    // 0x018
    Owner_1404C5080 tMember;               // 0x038
    Array_141523130 tArray;                 // 0x100
};

// Clears the object: destroys and frees the element array at 0x100, resets the member at 0x38, and sets
// both values at 0x08 and 0x10 to the default constant.
// 0x00000001404C1DC0
void sub_00000001404C1DC0(Object_1404C1DC0* pObject)
{
    sub_00000001401742E0(pObject->tArray.pData, pObject->tArray.pData + pObject->tArray.nCount);
    if (pObject->tArray.nCapacity >= 0)
    {
        void* pMemory = pObject->tArray.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->tArray.pData = nullptr;
    }
    sub_00000001404C5080(&pObject->tMember);
    void const* nDefault = (*(void const**)&g_0000000141576E20);
    pObject->nSecond = nDefault;
    pObject->nFirst = nDefault;
}
