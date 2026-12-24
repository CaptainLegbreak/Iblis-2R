typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Entry_140EE54D0
{
    void* pValue;                           // 0x00
    int nValue;                             // 0x08
};

struct Buffer_140EE54D0
{
    Entry_140EE54D0* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407A5400(Buffer_140EE54D0* pBuffer, unsigned int nCapacity);   // 0x00000001407A5400

struct Object_140EE54D0
{
    int nState;                             // 0x00
    void* apFields[9];                      // 0x08
    int nCount;                             // 0x50
    void* pField58;                         // 0x58
    Buffer_140EE54D0* pEntries;             // 0x60
    char unk0x68[0x10];
    Buffer_140EE54D0 tEntries;              // 0x78
};

// Constructs the object empty, with one entry made from the given value and number.
// 0x0000000140EE54D0
Object_140EE54D0* sub_0000000140EE54D0(Object_140EE54D0* pObject, void* pValue, const int* pValue2)
{
    Entry_140EE54D0 tEntry;
    Buffer_140EE54D0* pEntries = &pObject->tEntries;
    tEntry.pValue = pValue;
    pObject->nState = 0;
    for (int i = 0; i < 9; ++i)
        pObject->apFields[i] = 0;
    pObject->nCount = 0;
    pObject->pField58 = 0;
    pObject->pEntries = pEntries;
    pEntries->pData = 0;
    pEntries->nSize = 0;
    pEntries->nCapacity = 0;
    tEntry.nValue = *pValue2;
    if (sub_00000001407A5400(pEntries, 9))
    {
        pEntries->nSize = 1;
        Entry_140EE54D0* pSlot = pEntries->pData;
        if (pSlot)
            new (pSlot) Entry_140EE54D0(tEntry);
    }
    return pObject;
}
