struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern const char g_0000000141732118[];   // 0x0000000141732118
extern const char g_0000000141732180[];   // 0x0000000141732180
struct Writer1403265B0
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
// 0x00000001403265B0
void sub_00000001403265B0(Writer1403265B0* pWriter)
{
    pWriter->pVTable = g_0000000141732118;
    unsigned long long nLength = pWriter->pCursor - pWriter->pStart;
    if (nLength > pWriter->nLength)
    {
        pWriter->pBuffer[nLength] = 0;
        pWriter->nLength = nLength;
    }
    if (pWriter->nCapacity >= 0)
    {
        char* pBuffer = pWriter->pBuffer;
        sub_0000000140BB4BD0()->Free(pBuffer);
    }
    pWriter->pVTable = g_0000000141732180;
}
