// 0x0000000141244620  adds an element to a repeated message field: reuses a cleared element when one is left,
// otherwise grows the array when full and appends a newly built message.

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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417D5408[];   // 0x00000001417D5408

struct Message_141244620
{
    const void* pVtbl;              // 0x00
    void* pMetadata;                // 0x08
    void* apFields10[5];            // 0x10
    void* pField38;                 // 0x38
    void* pField40;                 // 0x40
    int nCachedSize;                // 0x48
    char pad0x4C[0x04];
    void* pField50;                 // 0x50
    void* pField58;                 // 0x58
};

inline Message_141244620* Construct_141244620(Message_141244620* pMessage)
{
    pMessage->pVtbl = g_00000001417D5408;
    pMessage->pMetadata = nullptr;
    pMessage->pField38 = nullptr;
    pMessage->pField40 = nullptr;
    pMessage->nCachedSize = 0;
    pMessage->apFields10[0] = nullptr;
    pMessage->apFields10[1] = nullptr;
    pMessage->apFields10[2] = nullptr;
    pMessage->apFields10[3] = nullptr;
    pMessage->apFields10[4] = nullptr;
    pMessage->pField50 = nullptr;
    pMessage->pField58 = nullptr;
    return pMessage;
}

struct RepeatedField_141244620
{
    Message_141244620** ppElements; // 0x00
    int nSize;                      // 0x08
    int nAllocated;                 // 0x0C
    int nCapacity;                  // 0x10
};

void sub_0000000140A692E0(RepeatedField_141244620* pField, int nCapacity);   // 0x0000000140A692E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000141244620
Message_141244620* sub_0000000141244620(RepeatedField_141244620* pField)
{
    if (pField->nSize < pField->nAllocated)
        return pField->ppElements[pField->nSize++];
    if (pField->nAllocated == pField->nCapacity)
        sub_0000000140A692E0(pField, pField->nCapacity + 1);
    void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
    Message_141244620* pMessage = pMemory ? Construct_141244620((Message_141244620*)pMemory) : nullptr;
    ++pField->nAllocated;
    pField->ppElements[pField->nSize++] = pMessage;
    return pMessage;
}
