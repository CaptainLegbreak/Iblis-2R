// Deleting destructor of a generated protobuf message whose single oneof holds one of eight sub-messages:
// deletes the set member, clears the case, destroys the metadata and frees the object when asked.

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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IMessage_14120B890
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_0000000141701990[];   // 0x0000000141701990
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Message_14120B890
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    char aUnk10[0x08];                  // 0x10
    union
    {
        IMessage_14120B890* pValue1;
        IMessage_14120B890* pValue2;
        IMessage_14120B890* pValue3;
        IMessage_14120B890* pValue4;
        IMessage_14120B890* pValue5;
        IMessage_14120B890* pValue6;
        IMessage_14120B890* pValue7;
        IMessage_14120B890* pValue8;
    };                                  // 0x18
    int aOneofCase[1];         // 0x20

    void clear_value()
    {
        switch (aOneofCase[0])
        {
        case 1: if (pValue1) pValue1->DeletingDestructor(1); break;
        case 2: if (pValue2) pValue2->DeletingDestructor(1); break;
        case 3: if (pValue3) pValue3->DeletingDestructor(1); break;
        case 4: if (pValue4) pValue4->DeletingDestructor(1); break;
        case 5: if (pValue5) pValue5->DeletingDestructor(1); break;
        case 6: if (pValue6) pValue6->DeletingDestructor(1); break;
        case 7: if (pValue7) pValue7->DeletingDestructor(1); break;
        case 8: if (pValue8) pValue8->DeletingDestructor(1); break;
        case 0: break;
        }
        aOneofCase[0] = 0;
    }
};

// 0x000000014120B890
Message_14120B890* sub_000000014120B890(Message_14120B890* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141701990;
    if (pObject->aOneofCase[0] != 0)
        pObject->clear_value();
    sub_0000000140A02FE0(&pObject->pMetadata);
    pObject->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
