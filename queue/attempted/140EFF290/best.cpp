typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

inline void FreeMemory_140EFF290(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_140EFF290;
void sub_0000000140EFF3C0(Object_140EFF290* pThis);   // 0x0000000140EFF3C0

struct Object_140EFF290
{
    unsigned char pad00[0x18];
    int n18;                                // 0x18
    unsigned char pad1C[4];
    void* pBuffer;                          // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C

    void FreeBuffer()
    {
        if (pBuffer)
        {
            FreeMemory_140EFF290(pBuffer);
            pBuffer = 0;
        }
    }

    void ResetEntries()
    {
        n18 = 0;
        sub_0000000140EFF3C0(this);
    }

    void ClearBuffer()
    {
        n28 = 0;
        FreeBuffer();
        n2C = 0;
    }
};

void sub_0000000140F006C0(Object_140EFF290* pThis);   // 0x0000000140F006C0

// Resets the object: frees its buffer, clears its counts, runs the inner reset, frees the buffer again and finishes the reset.
// 0x0000000140EFF290
void sub_0000000140EFF290(Object_140EFF290* pThis)
{
    pThis->ClearBuffer();
    pThis->ResetEntries();
    pThis->FreeBuffer();
    sub_0000000140F006C0(pThis);
}
