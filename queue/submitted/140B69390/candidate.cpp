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

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
struct Link_140B69390
{
    Link_140B69390* pNext;                // 0x00
    Link_140B69390* pPrev;                // 0x08

    void Remove()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};
inline void Close_140B69390(void*& hObject)
{
    if (hObject != (void*)-1)
    {
        CloseHandle(hObject);
        hObject = (void*)-1;
    }
}

struct Object_140B69390
{
    char unk0x00[0x30];
    void* hFirst;                           // 0x30, -1 when there is none
    void* hSecond;                          // 0x38
    Link_140B69390 tLink;                 // 0x40
};

// 0x0000000140B69390
Object_140B69390* sub_0000000140B69390(Object_140B69390* pObject, unsigned int nFlags)
{
    pObject->tLink.Remove();
    Close_140B69390(pObject->hSecond);
    Close_140B69390(pObject->hFirst);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
