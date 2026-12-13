extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
// Clears the message: the child message when present, the scalar field, the has-bits, then each repeated entry.
struct Child_14119DE30;
void sub_0000000140752410(Child_14119DE30* pChild);   // 0x0000000140752410

struct Entry_14119DE30
{
    void* p00;
    void* p08;
};
void sub_0000000140A7D770(Entry_14119DE30* pEntry);   // 0x0000000140A7D770

struct Repeated_14119DE30
{
    Entry_14119DE30* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};

struct Message_14119DE30
{
    void* pVtbl;                            // 0x00
    Repeated_14119DE30* pEntries;           // 0x08
    unsigned int aHasBits[1];               // 0x10
    char unk0x14[0x4];
    Child_14119DE30* pChild;                // 0x18
    char unk0x20[0x8];
    int n28;                                // 0x28
};

// 0x000000014119DE30
void sub_000000014119DE30(Message_14119DE30* pThis)
{
    if ((pThis->aHasBits[0] & 1) && pThis->pChild)
        sub_0000000140752410(pThis->pChild);
    pThis->n28 = 0;
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    Repeated_14119DE30* pEntries = pThis->pEntries;
    if (pEntries)
    {
        for (int i = 0; i < pEntries->nCount; ++i)
        {
            sub_0000000140A7D770(&pEntries->pData[i]);
            pEntries = pThis->pEntries;
        }
        pEntries->nCount = 0;
    }
}
