// 0x000000014057D950: move-constructs an object: copies the 0xB8-byte payload and the extra pointer, then takes over
// pOther's two pointers at 0xC0 and 0xC8 and its value at 0xD0, leaving pOther's pointers empty.

struct Payload_1402A5F00
{
    char data[0xB8];

    Payload_1402A5F00(const Payload_1402A5F00& other);   // 0x00000001402A5050
};

struct Object_14057D950
{
    Payload_1402A5F00 tPayload;             // 0x00
    void* pExtra;                           // 0xB8
    void* pFirst;                           // 0xC0
    void* pSecond;                          // 0xC8
    int nValue;                             // 0xD0
};

// 0x000000014057D950
Object_14057D950* sub_000000014057D950(Object_14057D950* pThis, Object_14057D950* pOther)
{
    pThis->tPayload.Payload_1402A5F00::Payload_1402A5F00(pOther->tPayload);
    pThis->pFirst = 0;
    pThis->pExtra = pOther->pExtra;
    pThis->nValue = pOther->nValue;
    pThis->pSecond = pOther->pSecond;
    pThis->pFirst = pOther->pFirst;
    pOther->pSecond = 0;
    pOther->pFirst = 0;
    return pThis;
}
