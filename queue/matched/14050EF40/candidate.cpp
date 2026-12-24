// 0x000000014050EF40: move-constructs an object: copies the 0xB8-byte payload and the extra pointer, then takes over
// pOther's two pointers at 0xC0 and 0xC8 and its value at 0xD0, leaving pOther's pointers empty.

struct Payload_14025E1B0
{
    char data[0xB8];

    Payload_14025E1B0(const Payload_14025E1B0& other);   // 0x000000014025D300
};

struct Object_14050EF40
{
    Payload_14025E1B0 tPayload;             // 0x00
    void* pExtra;                           // 0xB8
    void* pFirst;                           // 0xC0
    void* pSecond;                          // 0xC8
    int nValue;                             // 0xD0
};

// 0x000000014050EF40
Object_14050EF40* sub_000000014050EF40(Object_14050EF40* pThis, Object_14050EF40* pOther)
{
    pThis->tPayload.Payload_14025E1B0::Payload_14025E1B0(pOther->tPayload);
    pThis->pFirst = 0;
    pThis->pExtra = pOther->pExtra;
    pThis->nValue = pOther->nValue;
    pThis->pSecond = pOther->pSecond;
    pThis->pFirst = pOther->pFirst;
    pOther->pSecond = 0;
    pOther->pFirst = 0;
    return pThis;
}
