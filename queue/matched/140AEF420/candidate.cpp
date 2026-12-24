// Scalar deleting destructor: takes the object out of its list and closes its two handles.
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

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
struct Link_140AEF420
{
    Link_140AEF420* pNext;                // 0x00
    Link_140AEF420* pPrev;                // 0x08

    void Remove()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};
inline void Close_140AEF420(void*& hObject)
{
    if (hObject != (void*)-1)
    {
        CloseHandle(hObject);
        hObject = (void*)-1;
    }
}

struct Object_140AEF420
{
    char unk0x00[0x30];
    void* hFirst;                           // 0x30, -1 when there is none
    void* hSecond;                          // 0x38
    Link_140AEF420 tLink;                 // 0x40
};

// 0x0000000140AEF420
Object_140AEF420* sub_0000000140AEF420(Object_140AEF420* pObject, unsigned int nFlags)
{
    pObject->tLink.Remove();
    Close_140AEF420(pObject->hSecond);
    Close_140AEF420(pObject->hFirst);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
