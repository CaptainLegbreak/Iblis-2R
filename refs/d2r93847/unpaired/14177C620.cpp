// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x14177B3F0), then the final vtable 0x14201B840. Written from the disassembly as a plain
// function.

struct sub_000000014177C620_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_000000014201B840;   // 0x000000014201B840
void sub_000000014177B3F0(void* pObject, void* pMember);   // 0x000000014177B3F0

// 0x000000014177C620
sub_000000014177C620_Object* sub_000000014177C620(sub_000000014177C620_Object* pSource, sub_000000014177C620_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_000000014177B3F0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_000000014201B840;
    return pDest;
}
