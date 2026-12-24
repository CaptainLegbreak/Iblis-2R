// Destroys an object's members in reverse order: two arrays of shared pointers (0x120, 0xC8), a string (0x78)
// and the array of 0x40-byte elements at 0x18.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Array_1408AF7E0;
void sub_00000001408AF7E0(Array_1408AF7E0* pArray);   // 0x00000001408AF7E0

struct SharedArray_1408AF710
{
    SharedPtr_1404D9940* pData;             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Destroy()
    {
        sub_00000001404D9940(pData, (SharedPtr_1404D9940*)((char*)pData + nCount * 16));
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct String_1408AF710
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
};

struct Object_1408AF710
{
    char unk0x00[0x18];
    char tElements[0x18];                   // 0x18, Array_1408AF7E0
    char unk0x30[0x78 - 0x30];
    String_1408AF710 sName;                 // 0x78
    char unk0xA0[0xC8 - 0xA0];
    SharedArray_1408AF710 tFirst;           // 0xC8
    char unk0xE0[0x120 - 0xE0];
    SharedArray_1408AF710 tSecond;          // 0x120
};

// 0x00000001408AF710
void sub_00000001408AF710(Object_1408AF710* pObject)
{
    pObject->tSecond.Destroy();
    pObject->tFirst.Destroy();
    if (!pObject->sName.bNotOwned)
    {
        char* pOld = pObject->sName.pData;
        sub_0000000140B3AC60()->Free(pOld);
    }
    sub_00000001408AF7E0((Array_1408AF7E0*)pObject->tElements);
}
