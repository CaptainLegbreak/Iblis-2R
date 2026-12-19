// Ported by tools/clone_port.py from the verified 0x00000001407ED9C0 (sub_00000001407ED9C0): the same code once relocations are masked.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Buffer_1407ED9C0;

bool sub_00000001407E47E0(Buffer_1407ED9C0* pThis, unsigned int nCapacity);   // 0x00000001407E47E0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Buffer_1407ED9C0
{
    unsigned int* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 32-bit entries, growing this one when the source is larger.
// 0x0000000140F50E70
Buffer_1407ED9C0* sub_0000000140F50E70(Buffer_1407ED9C0* pThis, const Buffer_1407ED9C0* pOther)
{
    if (pOther != pThis)
    {
        unsigned int* pDest = pThis->pData;
        const unsigned int* pSource = pOther->pData;
        unsigned int nSize = pOther->nSize;
        if (pSource != pDest)
        {
            pThis->nSize = 0;
            if (pSource && nSize)
            {
                if (nSize > pThis->nCapacity)
                {
                    if (!sub_00000001407E47E0(pThis, nSize))
                        return pThis;
                    pDest = pThis->pData;
                }
                pThis->nSize = nSize;
                memcpy(pDest, pSource, nSize * sizeof(unsigned int));
            }
        }
    }
    return pThis;
}
