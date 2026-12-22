extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

struct Clearable_14141F820
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();       // 0x18
};

template <class T>
struct PtrArray_14141F820
{
    T** ppData;                 // 0x00
    int nCount;                 // 0x08
    int nCapacity;              // 0x0C
    void* p10;                  // 0x10

    void Clear()
    {
        for (int i = 0; i < nCount; ++i)
            ppData[i]->Clear();
        nCount = 0;
    }
};

struct Record_14141F820
{
    void* pVtbl;                                        // 0x00
    ProtoString_1413B9650 sName;                        // 0x08
    char pad0x18[0x30 - 0x18];
    unsigned int aHasBits[1];                           // 0x30
    PtrArray_14141F820<ProtoString_1413B9650> tFirst;   // 0x38
    PtrArray_14141F820<ProtoString_1413B9650> tSecond;  // 0x50
    PtrArray_14141F820<ProtoString_1413B9650> tThird;   // 0x68
    PtrArray_14141F820<Clearable_14141F820> tChildren;  // 0x80

    void sub_000000014141F820();
};

// Empties the three string lists and the child list (clearing each entry, keeping the storage), then the has-bits and the name.
// 0x000000014141F820
void Record_14141F820::sub_000000014141F820()
{
    tFirst.Clear();
    tSecond.Clear();
    tThird.Clear();
    tChildren.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    sName.Clear();
}
