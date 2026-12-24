typedef void (*FreeFunc)(void* p);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Object_140B05560;
void sub_0000000140B056A0(Object_140B05560* pThis);   // 0x0000000140B056A0

struct Owner_140B0B660
{
    unsigned char pad000[0x358];
    unsigned char tInner[0x760 - 0x358];   // 0x358 (an Object_140B05560)
    void* aBlocks[0x50];                   // 0x760
    void* aExtra[6];                       // 0x9E0
    unsigned char pad0A10[0xB00 - 0xA10];
    void* pBufferB00;                      // 0xB00
    void* pBufferB08;                      // 0xB08
    unsigned char pad0B10[0x10];
    bool bOwnsB00;                         // 0xB20
    bool bOwnsB08;                         // 0xB21
};

// Frees the 80 blocks and the 6 extra blocks, the two owned buffers, then resets the inner object.
// 0x0000000140B0B660
void sub_0000000140B0B660(Owner_140B0B660* pThis)
{
    for (int i = 0; i < 0x50; ++i)
    {
        gpfn_00000001418A86E8(pThis->aBlocks[i]);
        pThis->aBlocks[i] = nullptr;
    }
    for (int i = 0; i < 6; ++i)
    {
        gpfn_00000001418A86E8(pThis->aExtra[i]);
        pThis->aExtra[i] = nullptr;
    }
    if (pThis->bOwnsB08)
    {
        gpfn_00000001418A86E8(pThis->pBufferB08);
        pThis->bOwnsB08 = false;
    }
    pThis->pBufferB08 = nullptr;
    if (pThis->bOwnsB00)
    {
        gpfn_00000001418A86E8(pThis->pBufferB00);
        pThis->bOwnsB00 = false;
    }
    pThis->pBufferB00 = nullptr;
    sub_0000000140B056A0(reinterpret_cast<Object_140B05560*>(pThis->tInner));
}
