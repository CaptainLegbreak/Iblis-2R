// Destroys a range of 0xA0-byte entries: frees each entry's owned buffer, then runs the derived and base destructor steps.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Entry_140B9F340
{
    void* pVtable;                          // 0x00
    char aMember08[0x20];                   // 0x08
    void* pBuffer;                          // 0x28
    char aUnk30[0x08];
    long long nCapacity;                    // 0x38
    char aUnk40[0x60];
};

// 0x0000000140B9F340
void sub_0000000140B9F340(Entry_140B9F340* pFirst, Entry_140B9F340* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0)
        {
            void* pBuffer = pFirst->pBuffer;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
        pFirst->pVtable = g_00000001416DE220;
        sub_0000000140A02FE0(pFirst->aMember08);
        pFirst->pVtable = (void*)g_000000014167F0C8;
    }
}
