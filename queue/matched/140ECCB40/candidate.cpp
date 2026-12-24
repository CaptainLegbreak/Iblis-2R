// Ported by tools/clone_port.py from the verified 0x000000014077C8A0 (sub_000000014077C8A0): the same code once relocations are masked.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Buffer_14077C8A0;

bool sub_00000001407736C0(Buffer_14077C8A0* pThis, unsigned int nCapacity);   // 0x00000001407736C0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Buffer_14077C8A0
{
    unsigned int* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Copy-assigns a buffer of 32-bit entries, growing this one when the source is larger.
// 0x0000000140ECCB40
Buffer_14077C8A0* sub_0000000140ECCB40(Buffer_14077C8A0* pThis, const Buffer_14077C8A0* pOther)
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
                    if (!sub_00000001407736C0(pThis, nSize))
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
