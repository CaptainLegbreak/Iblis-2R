// 0x000000014107C7E0  sets one of six buffer slots from a counted buffer and keeps a bit per slot that says whether
// the slot holds data; a filled slot also records its size.

struct Buffer_14107C7E0
{
    const void* pData;   // 0x00
    unsigned int nSize;  // 0x08
    unsigned int nUnk0C; // 0x0C
};

struct Slots_14107C7E0
{
    unsigned int nFlags;           // 0x00
    unsigned int nSize;            // 0x04
    Buffer_14107C7E0 atBuffers[6]; // 0x08
};

static inline bool IsSet_14107C7E0(const Buffer_14107C7E0& tBuffer)
{
    { if (!(tBuffer.pData && tBuffer.nSize)) return false; return true; }
}

// 0x000000014107C7E0
void sub_000000014107C7E0(Slots_14107C7E0* pThis, const Buffer_14107C7E0* pBuffer, int nSlot)
{ Slots_14107C7E0* c_pThis = pThis; Slots_14107C7E0*& l_pThis = c_pThis;
    switch (nSlot)
    {
    case 0:
        l_pThis->atBuffers[0] = *pBuffer;
        if (IsSet_14107C7E0(*pBuffer))
        {
            l_pThis->nSize = pBuffer->nSize;
            l_pThis->nFlags |= 0x1;
        }
        else
            l_pThis->nFlags &= ~0x1u;
        break;
    case 1:
        l_pThis->atBuffers[1] = *pBuffer;
        if (IsSet_14107C7E0(*pBuffer))
        {
            l_pThis->nSize = pBuffer->nSize;
            l_pThis->nFlags |= 0x2;
        }
        else
            l_pThis->nFlags &= ~0x2u;
        break;
    case 2:
        l_pThis->atBuffers[2] = *pBuffer;
        if (IsSet_14107C7E0(*pBuffer))
        {
            l_pThis->nSize = pBuffer->nSize;
            l_pThis->nFlags |= 0x4;
        }
        else
            l_pThis->nFlags &= ~0x4u;
        break;
    case 3:
        l_pThis->atBuffers[3] = *pBuffer;
        if (IsSet_14107C7E0(*pBuffer))
        {
            l_pThis->nSize = pBuffer->nSize;
            l_pThis->nFlags |= 0x8;
        }
        else
            l_pThis->nFlags &= ~0x8u;
        break;
    case 4:
        l_pThis->atBuffers[4] = *pBuffer;
        if (IsSet_14107C7E0(*pBuffer))
        {
            l_pThis->nSize = pBuffer->nSize;
            l_pThis->nFlags |= 0x10;
        }
        else
            l_pThis->nFlags &= ~0x10u;
        break;
    case 5:
        l_pThis->atBuffers[5] = *pBuffer;
        if (IsSet_14107C7E0(*pBuffer))
        {
            l_pThis->nSize = pBuffer->nSize;
            l_pThis->nFlags |= 0x20;
        }
        else
            l_pThis->nFlags &= ~0x20u;
        break;
    }
}
