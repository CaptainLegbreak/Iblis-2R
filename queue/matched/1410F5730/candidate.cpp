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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Message141222990;
// written by one file alone (protobuf_AddDesc), which whole-program optimisation knew
static Message141222990* BatchUnsubscribeRequest_default_instance_;   // 0x0000000141E0FF70
extern void* g_00000001417E0AC0[];   // 0x00000001417E0AC0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Part_1410F5730
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};
// A protobuf BatchUnsubscribeRequest.
struct Message_1410F5730
{
    const void* pVtbl;                      // 0x00
    void* pUnknownFields;                   // 0x08
    char pad10[0x08];
    Part_1410F5730* pAgent;                 // 0x18
    char aTargets[0x18];                    // 0x20
    __forceinline ~Message_1410F5730()
    {
        pVtbl = g_00000001417E0AC0;
        if (this != (Message_1410F5730*)BatchUnsubscribeRequest_default_instance_ && pAgent)
            pAgent->DeletingDestructor(1);
        sub_0000000140724520((Array_140724520*)aTargets);
        sub_0000000140A7CCF0(&pUnknownFields);
        pVtbl = g_000000014176C5F0;
    }
};
struct Holder_1410F5730
{
    void* pUnk00;                           // 0x00
    Message_1410F5730 tRequest;             // 0x08
};
// The deleting destructor of what holds the request.
// 0x00000001410F5730
Holder_1410F5730* sub_00000001410F5730(Holder_1410F5730* pThis, unsigned int nFlags)
{
    pThis->~Holder_1410F5730();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
