typedef void (*Free_00000001407EA2B0)(void* pMemory, int nFlags);
extern Free_00000001407EA2B0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

struct Owner_00000001407EA2B0
{
    char aPad[0x78];
    void* pBuffer;
};

// 0x00000001407EA2B0
void sub_00000001407EA2B0(Owner_00000001407EA2B0* pOwner)
{
    if (pOwner->pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOwner->pBuffer, 0);
        else
            sub_00000001407E3030(pOwner->pBuffer, 0);
        pOwner->pBuffer = nullptr;
    }
}
