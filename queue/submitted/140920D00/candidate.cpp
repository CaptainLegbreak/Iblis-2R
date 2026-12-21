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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Array_140920DD0;
void sub_0000000140920DD0(Array_140920DD0* pArray);   // 0x0000000140920DD0

struct SharedArray_140920D00
{
    SharedPtr_140548190* pData;             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Destroy()
    {
        sub_0000000140548190(pData, (SharedPtr_140548190*)((char*)pData + nCount * 16));
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct String_140920D00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
};

struct Object_140920D00
{
    char unk0x00[0x18];
    char tElements[0x18];                   // 0x18, Array_140920DD0
    char unk0x30[0x78 - 0x30];
    String_140920D00 sName;                 // 0x78
    char unk0xA0[0xC8 - 0xA0];
    SharedArray_140920D00 tFirst;           // 0xC8
    char unk0xE0[0x120 - 0xE0];
    SharedArray_140920D00 tSecond;          // 0x120
};

// 0x0000000140920D00
void sub_0000000140920D00(Object_140920D00* pObject)
{
    pObject->tSecond.Destroy();
    pObject->tFirst.Destroy();
    if (!pObject->sName.bNotOwned)
    {
        char* pOld = pObject->sName.pData;
        sub_0000000140BB4BD0()->Free(pOld);
    }
    sub_0000000140920DD0((Array_140920DD0*)pObject->tElements);
}
