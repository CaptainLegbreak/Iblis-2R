struct Message_1411B2BA0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    void* p10;                              // 0x10
    const void* p18;                        // 0x18
    const void* p20;                        // 0x20
    void* p28;                              // 0x28
};

extern const char g_00000001417CFF80[];   // 0x00000001417CFF80
extern const void* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140713320();   // 0x0000000140713320
void sub_00000001411B2EE0(Message_1411B2BA0* pThis, const Message_1411B2BA0* pFrom);   // 0x00000001411B2EE0

// Copy constructor of a protobuf message: clear the fields to their defaults, then merge from the source.
// 0x00000001411B2BA0
Message_1411B2BA0* sub_00000001411B2BA0(Message_1411B2BA0* pThis, const Message_1411B2BA0* pFrom)
{
    pThis->pVtbl = g_00000001417CFF80;
    pThis->pMetadata = 0;
    sub_0000000140713320();
    pThis->p10 = 0;
    pThis->p18 = g_0000000141DEAF58;
    pThis->p20 = g_0000000141DEAF58;
    pThis->p28 = 0;
    sub_00000001411B2EE0(pThis, pFrom);
    return pThis;
}
