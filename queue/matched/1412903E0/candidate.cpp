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

struct IMessage_1412903E0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417EEFC0[];   // 0x00000001417EEFC0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Message_1412903E0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    char aUnk10[0x08];                  // 0x10
    union
    {
        IMessage_1412903E0* pValue1;
        IMessage_1412903E0* pValue2;
        IMessage_1412903E0* pValue3;
        IMessage_1412903E0* pValue4;
        IMessage_1412903E0* pValue5;
        IMessage_1412903E0* pValue6;
        IMessage_1412903E0* pValue7;
        IMessage_1412903E0* pValue8;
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

// 0x00000001412903E0
Message_1412903E0* sub_00000001412903E0(Message_1412903E0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417EEFC0;
    if (pObject->aOneofCase[0] != 0)
        pObject->clear_value();
    sub_0000000140A7CCF0(&pObject->pMetadata);
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
