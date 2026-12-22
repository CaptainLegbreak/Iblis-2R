struct Buffer_1407ED9C0
{
    unsigned int* pData;                    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    void SetSize(unsigned int nNewSize);
};

bool sub_00000001407EA3C0(Buffer_1407ED9C0* pThis, unsigned int nCapacity);   // 0x00000001407EA3C0

// Sets the size, growing the storage (by half again plus 8) when it is too small; keeps the old size on failure.
inline void Buffer_1407ED9C0::SetSize(unsigned int nNewSize)
{
    if (nNewSize > nSize)
    {
        if (nCapacity == 0)
        {
            if (!sub_00000001407EA3C0(this, nNewSize))
                return;
        }
        else if (nNewSize > nCapacity)
        {
            unsigned int nGrow;
            if (nNewSize == 0)
            {
                nGrow = 8;
            }
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return;
            }
            if (!sub_00000001407EA3C0(this, nGrow))
                return;
        }
    }
    nSize = nNewSize;
}

struct Object_141047ED0
{
    char unk0x00[0x10];
    int nMode;                              // 0x10
    char unk0x14[0x30 - 0x14];
    unsigned int nCount;                    // 0x30
    char unk0x34[0x38 - 0x34];
    Buffer_1407ED9C0 tValues;               // 0x38
    unsigned int nFilled;                   // 0x40
};

// In mode 2, sizes the value buffer to twice the count and zeroes the entries past the filled ones; otherwise
// forgets the filled count.
// 0x0000000141047ED0
void sub_0000000141047ED0(Object_141047ED0* pThis)
{
    if (pThis->nMode == 2)
    {
        unsigned int nTotal = pThis->nCount * 2;
        unsigned int nFilled = pThis->nFilled;
        if (nFilled != nTotal)
        {
            Buffer_1407ED9C0* pValues = &pThis->tValues;
            pValues->SetSize(nTotal);
            for (unsigned int i = nFilled; i < nTotal; ++i)
                pValues->pData[i] = 0;
        }
    }
    else
    {
        pThis->nFilled = 0;
    }
}
