struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1401B1C30
{
    char aData[0x28];
};

struct Array_1415B18B0
{
    Element_1401B1C30* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001401B1C30(Element_1401B1C30* pBegin, Element_1401B1C30* pEnd);   // 0x00000001401B1C30

struct Owner_140533920
{
    char aData[0xC8];
};
void sub_0000000140533920(Owner_140533920* pOwner);   // 0x0000000140533920

extern const void* const g_0000000141658BC0;   // 0x0000000141658BC0

struct Object_140530660
{
    void* pUnk00;                           // 0x000
    void const* nFirst;                    // 0x008
    void const* nSecond;                   // 0x010
    char unk0x018[0x20];                    // 0x018
    Owner_140533920 tMember;               // 0x038
    Array_1415B18B0 tArray;                 // 0x100
};

// Clears the object: destroys and frees the element array at 0x100, resets the member at 0x38, and sets
// both values at 0x08 and 0x10 to the default constant.
// 0x0000000140530660
void sub_0000000140530660(Object_140530660* pObject)
{
    sub_00000001401B1C30(pObject->tArray.pData, pObject->tArray.pData + pObject->tArray.nCount);
    if (pObject->tArray.nCapacity >= 0)
    {
        void* pMemory = pObject->tArray.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->tArray.pData = nullptr;
    }
    sub_0000000140533920(&pObject->tMember);
    void const* nDefault = (*(void const**)&g_0000000141658BC0);
    pObject->nSecond = nDefault;
    pObject->nFirst = nDefault;
}
