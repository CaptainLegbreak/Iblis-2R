// Accessor shape read from the disassembly.

// Scalar deleting destructor of a Steam callback: resets the vtable, unregisters the callback when registered, and
// frees the object through the default allocator when asked.

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct CallbackBase_1407B6F60
{
    const void* pVtbl;                      // 0x00
    unsigned char nCallbackFlags;           // 0x08
};

struct sub_00000001407B6C00_Client
{
    char unk0x00[0x68];                                              // +0x00
    void (*pUnregisterCallback)(CallbackBase_1407B6F60* pCallback);  // +0x68
};

typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
extern const char g_00000001417534E8[];   // 0x00000001417534E8

// 0x00000001407B6F60
CallbackBase_1407B6F60* sub_00000001407B6F60(CallbackBase_1407B6F60* pCallback, unsigned int nFlags)
{
    pCallback->pVtbl = g_00000001417534E8;
    if (pCallback->nCallbackFlags & 1)
    {
        if (g_0000000141F40E20)
            g_0000000141F40E20->pUnregisterCallback(pCallback);
    }
    if (nFlags & 1)
    {
        GetAllocator()->Free(pCallback);
    }
    return pCallback;
}
