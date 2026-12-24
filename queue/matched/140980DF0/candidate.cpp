struct Buffer_140980DF0
{
    char unk0x00[0x0C];
    unsigned int nCapacity;             // 0x0C
    char unk0x10[0x08];
    short nUsed;                        // 0x18
    char unk0x1A[0x60 - 0x1A];
    short nPending;                     // 0x60
};

struct Stack_140980DF0
{
    short nCount;                       // 0x00
    unsigned short nTop;                // 0x02
    char unk0x04[0x14];
    unsigned short* pData;              // 0x18
};

struct Object_140980DF0
{
    char unk0x00[0x18];
    Buffer_140980DF0* pBuffer;          // 0x18
    char unk0x20[0x08];
    Stack_140980DF0* pStack;            // 0x28
    char unk0x30[0x59 - 0x30];
    bool bActive;                       // 0x59
};

int sub_0000000140962F80(Buffer_140980DF0* pBuffer, int nArg1, int nArg2);   // 0x0000000140962F80
// iblis: differs the verified Unk1409F3410Buffer puts nCapacity at +0x8, but this caller reads the limit at +0xC and the counts at +0x18/+0x60, so it uses its own view of the buffer

// Grows the buffer when one more entry would not fit.
inline int EnsureRoom_140980DF0(Buffer_140980DF0* pBuffer)
{
    if ((unsigned int)(pBuffer->nPending + 1 + pBuffer->nUsed) <= pBuffer->nCapacity)
        return 0;
    return sub_0000000140962F80(pBuffer, 0, 1);
}

// 0x0000000140980DF0
int sub_0000000140980DF0(Object_140980DF0* pObject)
{
    Stack_140980DF0* pStack = pObject->pStack;
    if (!pObject->bActive)
    {
        ++pStack->nCount;
        return 0;
    }
    Buffer_140980DF0* pBuffer = pObject->pBuffer;
    int nResult = EnsureRoom_140980DF0(pBuffer);
    if (nResult == 0)
    {
        if (pStack->nCount > 0)
            pStack->pData[pStack->nCount - 1] = pStack->nTop - 1;
        ++pStack->nCount;
    }
    return nResult;
}
