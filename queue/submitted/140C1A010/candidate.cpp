// Destroys a range of 0xA0-byte entries: frees each entry's owned buffer, then runs the derived and base destructor steps.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Entry_140C1A010
{
    void* pVtable;                          // 0x00
    char aMember08[0x20];                   // 0x08
    void* pBuffer;                          // 0x28
    char aUnk30[0x08];
    long long nCapacity;                    // 0x38
    char aUnk40[0x60];
};

// 0x0000000140C1A010
void sub_0000000140C1A010(Entry_140C1A010* pFirst, Entry_140C1A010* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0)
        {
            void* pBuffer = pFirst->pBuffer;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
        pFirst->pVtable = g_00000001417CBF80;
        sub_0000000140A7CCF0(pFirst->aMember08);
        pFirst->pVtable = (void*)g_000000014176C5F0;
    }
}
