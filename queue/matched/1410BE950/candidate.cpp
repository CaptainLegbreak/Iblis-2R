// 0x00000001410BE950: constructor of a stream-like class with a virtual base: sets the vbtable and the
// buffer member, then builds the virtual base in place around the buffer and runs the buffer's init.

extern const int g_00000001416D85D0[];   // 0x00000001416D85D0
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_0000000141645B18[];   // 0x0000000141645B18
extern void* g_00000001416D85C8[];   // 0x00000001416D85C8

struct VirtualBase_1410BE950
{
    void** pVtbl;                           // 0x00
    char* pBuffer;                          // 0x08
    int bNoBuffer;                          // 0x10
};

struct Stream_1410BE950
{
    const int* volatile pVbtable;                 // 0x00
    char aBuffer[0x70];                     // 0x08
    void** pBufferVtbl;                     // 0x78
    void* p80;                              // 0x80
    int n88;                                // 0x88
};

struct StreamBuffer_1410BE350;
StreamBuffer_1410BE350* sub_00000001410BED80(StreamBuffer_1410BE350* pBuffer);   // 0x00000001410BED80

// 0x00000001410BE950
Stream_1410BE950* sub_00000001410BE950(Stream_1410BE950* pThis)
{ Stream_1410BE950*& l_pThis = pThis;
    l_pThis->pVbtable = g_00000001416D85D0;
    l_pThis->p80 = nullptr;
    l_pThis->pBufferVtbl = ((void**)((char*)g_0000000141645A60));
    l_pThis->n88 = 0;
    char* pBuffer = l_pThis->aBuffer;
    ((VirtualBase_1410BE950*)((char*)l_pThis + l_pThis->pVbtable[1]))->pVtbl = ((void**)((char*)g_0000000141645B18));
    VirtualBase_1410BE950* pBase = (VirtualBase_1410BE950*)((char*)l_pThis + l_pThis->pVbtable[1]);
    pBase->pBuffer = pBuffer;
    pBase->bNoBuffer = pBuffer == nullptr;
    ((VirtualBase_1410BE950*)((char*)l_pThis + l_pThis->pVbtable[1]))->pVtbl = g_00000001416D85C8;
    sub_00000001410BED80((StreamBuffer_1410BE350*)pBuffer);
    return l_pThis;
}
