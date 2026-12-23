// 0x0000000141142F90: constructor of a stream-like class with a virtual base: sets the vbtable and the
// buffer member, then builds the virtual base in place around the buffer and runs the buffer's init.

extern const int g_00000001417C5BD8[];   // 0x00000001417C5BD8
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141732110[];   // 0x0000000141732110
extern void* g_00000001417C5BD0[];   // 0x00000001417C5BD0

struct VirtualBase_141142F90
{
    void** pVtbl;                           // 0x00
    char* pBuffer;                          // 0x08
    int bNoBuffer;                          // 0x10
};

struct Stream_141142F90
{
    const int* volatile pVbtable;                 // 0x00
    char aBuffer[0x70];                     // 0x08
    void** pBufferVtbl;                     // 0x78
    void* p80;                              // 0x80
    int n88;                                // 0x88
};

struct StreamBuffer_141142990;
StreamBuffer_141142990* sub_00000001411433C0(StreamBuffer_141142990* pBuffer);   // 0x00000001411433C0

// 0x0000000141142F90
Stream_141142F90* sub_0000000141142F90(Stream_141142F90* pThis)
{ Stream_141142F90*& l_pThis = pThis;
    l_pThis->pVbtable = g_00000001417C5BD8;
    l_pThis->p80 = nullptr;
    l_pThis->pBufferVtbl = ((void**)((char*)g_00000001417320E0));
    l_pThis->n88 = 0;
    char* pBuffer = l_pThis->aBuffer;
    ((VirtualBase_141142F90*)((char*)l_pThis + l_pThis->pVbtable[1]))->pVtbl = ((void**)((char*)g_0000000141732110));
    VirtualBase_141142F90* pBase = (VirtualBase_141142F90*)((char*)l_pThis + l_pThis->pVbtable[1]);
    pBase->pBuffer = pBuffer;
    pBase->bNoBuffer = pBuffer == nullptr;
    ((VirtualBase_141142F90*)((char*)l_pThis + l_pThis->pVbtable[1]))->pVtbl = g_00000001417C5BD0;
    sub_00000001411433C0((StreamBuffer_141142990*)pBuffer);
    return l_pThis;
}
