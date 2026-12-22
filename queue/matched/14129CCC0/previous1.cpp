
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IMessage_14129CCC0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

extern const char g_00000001417F0010[];   // 0x00000001417F0010
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Message_14129CCC0;
extern Message_14129CCC0* g_0000000141E10430;   // 0x0000000141E10430
// iblis: differs only compared by address against this message (the default instance)

inline void FreeIfSet_14129CCC0(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct Message_14129CCC0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    char aUnk10[0x08];                  // 0x10
    char tRepeated[0x18];               // 0x18, Array_140724520
    void* pRep;                         // 0x30
    char aUnk38[0x18];                  // 0x38
    IMessage_14129CCC0* pChild;         // 0x50
};

// Deleting destructor of a generated protobuf message: deletes the sub-message unless this is the default
// instance, frees the repeated field's block, destroys the repeated message field and the metadata, and frees the
// object when asked.
// 0x000000014129CCC0
Message_14129CCC0* sub_000000014129CCC0(Message_14129CCC0* pObject, unsigned int nFlags)
{
    if (pObject == g_0000000141E10430)
        pObject->pVtbl = g_00000001417F0010;
    else
    {
        pObject->pVtbl = g_00000001417F0010;
        if (pObject->pChild)
            pObject->pChild->DeletingDestructor(1);
    }
    FreeIfSet_14129CCC0(pObject->pRep);
    sub_0000000140724520((Array_140724520*)pObject->tRepeated);
    sub_0000000140A7CCF0(&pObject->pMetadata);
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
