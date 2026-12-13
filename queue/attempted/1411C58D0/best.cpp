struct Message_1411C58D0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20
};

unsigned char* sub_0000000140A6CCA0(void** ppMetadata, unsigned char* pOut);   // 0x0000000140A6CCA0

// Serializes the set fields, then the unknown fields.
// 0x00000001411C58D0
unsigned char* sub_00000001411C58D0(Message_1411C58D0* pThis, unsigned char* pOut)
{
    if (pThis->pMetadata && ((void**)pThis->pMetadata)[1])
        return sub_0000000140A6CCA0(&pThis->pMetadata, pOut);
    return pOut;
}
