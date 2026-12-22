extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

struct Entry_000000014092A1C0
{
    unsigned long long aData[2];
};

struct Object_000000014092A1C0
{
    Entry_000000014092A1C0 aEntries[4];     // 0x00
    float fScale;                           // 0x40
    char aUnk44[0x48 - 0x44];
    void* pUnk48;                           // 0x48
    void* pUnk50;                           // 0x50
    void* pUnk58;                           // 0x58
    void* pUnk60;                           // 0x60
    void* pUnk68;                           // 0x68
    void* pUnk70;                           // 0x70
};

// Resets the object: the four entries, the pointers, and the scale back to 1.
// 0x000000014092A1C0
void sub_000000014092A1C0(Object_000000014092A1C0* pThis)
{
    if (!pThis)
        return;
    for (unsigned int i = 0; i < 4; ++i)
        sub_00000001403264A0(&pThis->aEntries[i]);
    memset(&pThis->pUnk48, 0, sizeof(pThis->pUnk48));
    pThis->pUnk50 = nullptr;
    pThis->pUnk58 = nullptr;
    pThis->pUnk60 = nullptr;
    pThis->pUnk68 = nullptr;
    memset(&pThis->pUnk70, 0, sizeof(pThis->pUnk70));
    pThis->fScale = 1.0f;
}
