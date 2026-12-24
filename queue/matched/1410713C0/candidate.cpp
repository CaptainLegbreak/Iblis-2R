struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Message141222990;
// written by one file alone (protobuf_AddDesc), which whole-program optimisation knew
static Message141222990* BatchUnsubscribeRequest_default_instance_;   // 0x0000000141D20D60
extern void* g_00000001416F33E0[];   // 0x00000001416F33E0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Part_1410713C0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// A protobuf BatchUnsubscribeRequest.
struct Message_1410713C0
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    char pad10[0x08];
    Part_1410713C0* pAgent;                 // 0x18
    char aTargets[0x18];                    // 0x20
    __forceinline ~Message_1410713C0()
    {
        pVtbl = g_00000001416F33E0;
        if (this != (Message_1410713C0*)BatchUnsubscribeRequest_default_instance_ && pAgent)
            pAgent->DeletingDestructor(1);
        sub_00000001406B4820((Array_1406B4820*)aTargets);
        sub_0000000140A02FE0(&pUnknownFields);
        pVtbl = g_000000014167F0C8;
    }
};
struct Holder_1410713C0
{
    void* pUnk00;                           // 0x00
    Message_1410713C0 tRequest;             // 0x08
};
// The deleting destructor of what holds the request.
// 0x00000001410713C0
Holder_1410713C0* sub_00000001410713C0(Holder_1410713C0* pThis, unsigned int nFlags)
{
    pThis->~Holder_1410713C0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
