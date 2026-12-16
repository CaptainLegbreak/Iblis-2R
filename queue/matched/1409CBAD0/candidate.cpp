// Empties every list in the object and in each of its child records (sizes only, storage kept); always succeeds.
struct List_1409CBAD0
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct Child_1409CBAD0
{
    char unk0x00[0x10];
    unsigned long long nCount;              // 0x10
    List_1409CBAD0 aLists[4];               // 0x18
};

struct Object_1409CBAD0
{
    char unk0x00[0xB0];
    List_1409CBAD0 tListB0;                 // 0xB0
    unsigned long long nC8;                 // 0xC8
    char unk0xD0[8];
    List_1409CBAD0 aLists[7];               // 0xD8
    char unk0x180[0x28];
    Child_1409CBAD0** ppChildren;           // 0x1A8
    unsigned long long nChildren;           // 0x1B0
};

// 0x00000001409CBAD0
bool sub_00000001409CBAD0(Object_1409CBAD0* pObject)
{
    for (int i = 0; i < 7; ++i)
        pObject->aLists[i].nSize = 0;
    Child_1409CBAD0** ppEnd = pObject->ppChildren + pObject->nChildren;
    for (Child_1409CBAD0** ppChild = pObject->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        (*ppChild)->nCount = 0;
        for (int i = 0; i < 4; ++i)
            (*ppChild)->aLists[i].nSize = 0;
    }
    pObject->tListB0.nSize = 0;
    pObject->nC8 = 0;
    return true;
}
