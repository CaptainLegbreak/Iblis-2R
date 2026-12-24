struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_0000000141645A68[];   // 0x0000000141645A68
extern const char g_0000000141645B20[];   // 0x0000000141645B20
struct Writer1402DD0C0
{
    const void* pVTable;
    char _unk0x08[0x18];
    char* pStart;
    char* pCursor;
    char _unk0x30[0x8];
    char* pBuffer;
    unsigned long long nLength;
    long long nCapacity;
};

// Destructor: terminates the text at the cursor, frees an owned buffer, then becomes the base.
// 0x00000001402DD0C0
void sub_00000001402DD0C0(Writer1402DD0C0* pWriter)
{
    pWriter->pVTable = g_0000000141645A68;
    unsigned long long nLength = pWriter->pCursor - pWriter->pStart;
    if (nLength > pWriter->nLength)
    {
        pWriter->pBuffer[nLength] = 0;
        pWriter->nLength = nLength;
    }
    if (pWriter->nCapacity >= 0)
    {
        char* pBuffer = pWriter->pBuffer;
        sub_0000000140B3AC60()->Free(pBuffer);
    }
    pWriter->pVTable = g_0000000141645B20;
}
