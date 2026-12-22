struct Resource_1400F39F0
{
    unsigned int dwFlags;    // 0x00
    char pad4[8 - 4];
    void* pHandle;           // 0x08
    char pad10[0x28 - 0x10];
    void* pPending;          // 0x28
};

int sub_00000001400F3400(Resource_1400F39F0* pResource);   // 0x00000001400F3400
int sub_0000000140075F80(void* pHandle);                    // 0x0000000140075F80
void sub_00000001400F2E50(Resource_1400F39F0* pResource);  // 0x00000001400F2E50

// 0x00000001400F39F0
int sub_00000001400F39F0(Resource_1400F39F0* pResource)
{
    if (sub_00000001400F3400(pResource))
    {
        pResource->pPending = nullptr;
        if (sub_0000000140075F80(pResource->pHandle))
        {
            struct { unsigned int v; } dwFlagsHeld;   // non-original: a one-member struct decides the register
    dwFlagsHeld.v = pResource->dwFlags; unsigned int& dwFlags = dwFlagsHeld.v;
            dwFlags &= ~0x20u;
            dwFlags |= 0x80u;
            pResource->dwFlags = dwFlags;
            sub_00000001400F2E50(pResource);
        }
    }
    return 1;
}
