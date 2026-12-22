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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees a block through the installed free hook, or the default free when none is installed.
inline void FreeBlock_140F6C090(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

extern const char g_00000001417B0E90[];   // 0x00000001417B0E90
extern const char g_00000001417B02B8[];   // 0x00000001417B02B8

// A buffer record: its storage is freed with it.
struct Buffer_140F6C090
{
    void* pData;            // 0x00
};

// An object destroyed through its virtual destructor and then freed.
struct Owned_140F6C090
{
    virtual void Destroy(int nFlags);
};

struct Object_140F6C090
{
    const void* pVtbl;              // 0x00
    char a08[0x10];
    Buffer_140F6C090* pBuffer;      // 0x18
    Owned_140F6C090* pOwned;        // 0x20
};

// Scalar deleting destructor: frees the buffer record (its storage first), destroys and frees the owned object,
// restores the base vtable, then frees the object when bit 0 of the flags is set.
// 0x0000000140F6C090
Object_140F6C090* sub_0000000140F6C090(Object_140F6C090* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417B0E90;
    Buffer_140F6C090* pBuffer = pThis->pBuffer;
    if (pBuffer)
    {
        if (pBuffer->pData)
        {
            FreeBlock_140F6C090(pBuffer->pData);
            pBuffer->pData = nullptr;
        }
        FreeBlock_140F6C090(pBuffer);
    }
    Owned_140F6C090* pOwned = pThis->pOwned;
    if (pOwned)
    {
        pOwned->Destroy(0);
        FreeBlock_140F6C090(pOwned);
    }
    pThis->pVtbl = g_00000001417B02B8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
