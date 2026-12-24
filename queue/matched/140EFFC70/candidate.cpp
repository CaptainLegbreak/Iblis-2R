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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Buffers_140EFFD10;
void sub_0000000140EFFD10(Buffers_140EFFD10* pBuffers);   // 0x0000000140EFFD10
struct Array_140E5F3C0;
void sub_0000000140E5F3C0(Array_140E5F3C0* pArray);   // 0x0000000140E5F3C0

struct Buffer_140EFFC70
{
    void* pData;                            // 0x00
    char aUnknown08[0x08];

    ~Buffer_140EFFC70()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
            pData = 0;
        }
    }
};

struct Object_140EFFC70
{
    char aUnknown00[0x40];
    Buffer_140EFFC70 tBuffer;               // 0x40
    char aMember[8];                        // 0x50
};

// The destructor: destroys the member at +0x50, frees the buffer through the installed free hook (or the default
// free) and clears it, then runs the base destructor.
inline void Destroy_140EFFC70(Object_140EFFC70* pObject)
{
    sub_0000000140E5F3C0((Array_140E5F3C0*)pObject->aMember);
    pObject->tBuffer.~Buffer_140EFFC70();
    sub_0000000140EFFD10(reinterpret_cast<Buffers_140EFFD10*>(pObject));
}

// Scalar deleting destructor: destroys, then frees the object when bit 0 of the flags is set.
// 0x0000000140EFFC70
Object_140EFFC70* sub_0000000140EFFC70(Object_140EFFC70* pObject, unsigned int nFlags)
{
    Destroy_140EFFC70(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
