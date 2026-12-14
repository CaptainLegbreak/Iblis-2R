struct Buffer_1409F3A00
{
    char unk0x00[0x0C];
    unsigned int nCapacity;             // 0x0C
    char unk0x10[0x08];
    short nUsed;                        // 0x18
    char unk0x1A[0x60 - 0x1A];
    short nPending;                     // 0x60
};

struct Stack_1409F3A00
{
    short nCount;                       // 0x00
    unsigned short nTop;                // 0x02
    char unk0x04[0x14];
    unsigned short* pData;              // 0x18
};

struct Object_1409F3A00
{
    char unk0x00[0x18];
    Buffer_1409F3A00* pBuffer;          // 0x18
    char unk0x20[0x08];
    Stack_1409F3A00* pStack;            // 0x28
    char unk0x30[0x59 - 0x30];
    bool bActive;                       // 0x59
};

int sub_00000001409D5B90(Buffer_1409F3A00* pBuffer, int nArg1, int nArg2);   // 0x00000001409D5B90
// iblis: differs the verified Unk1409F3410Buffer puts nCapacity at +0x8, but this caller reads the limit at +0xC and the counts at +0x18/+0x60, so it uses its own view of the buffer

// Grows the buffer when one more entry would not fit.
inline int EnsureRoom_1409F3A00(Buffer_1409F3A00* pBuffer)
{
    if ((unsigned int)(pBuffer->nPending + 1 + pBuffer->nUsed) <= pBuffer->nCapacity)
        return 0;
    return sub_00000001409D5B90(pBuffer, 0, 1);
}

// 0x00000001409F3A00
int sub_00000001409F3A00(Object_1409F3A00* pObject)
{
    Stack_1409F3A00* pStack = pObject->pStack;
    if (!pObject->bActive)
    {
        ++pStack->nCount;
        return 0;
    }
    Buffer_1409F3A00* pBuffer = pObject->pBuffer;
    int nResult = EnsureRoom_1409F3A00(pBuffer);
    if (nResult == 0)
    {
        if (pStack->nCount > 0)
            pStack->pData[pStack->nCount - 1] = pStack->nTop - 1;
        ++pStack->nCount;
    }
    return nResult;
}
