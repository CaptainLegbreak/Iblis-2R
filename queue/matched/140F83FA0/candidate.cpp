struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Buffers_140F84040;
void sub_0000000140F84040(Buffers_140F84040* pBuffers);   // 0x0000000140F84040
struct Array_140EE3690;
void sub_0000000140EE3690(Array_140EE3690* pArray);   // 0x0000000140EE3690

struct Buffer_140F83FA0
{
    void* pData;                            // 0x00
    char aUnknown08[0x08];

    ~Buffer_140F83FA0()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = 0;
        }
    }
};

struct Object_140F83FA0
{
    char aUnknown00[0x40];
    Buffer_140F83FA0 tBuffer;               // 0x40
    char aMember[8];                        // 0x50
};

// The destructor: destroys the member at +0x50, frees the buffer through the installed free hook (or the default
// free) and clears it, then runs the base destructor.
inline void Destroy_140F83FA0(Object_140F83FA0* pObject)
{
    sub_0000000140EE3690((Array_140EE3690*)pObject->aMember);
    pObject->tBuffer.~Buffer_140F83FA0();
    sub_0000000140F84040(reinterpret_cast<Buffers_140F84040*>(pObject));
}

// Scalar deleting destructor: destroys, then frees the object when bit 0 of the flags is set.
// 0x0000000140F83FA0
Object_140F83FA0* sub_0000000140F83FA0(Object_140F83FA0* pObject, unsigned int nFlags)
{
    Destroy_140F83FA0(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
