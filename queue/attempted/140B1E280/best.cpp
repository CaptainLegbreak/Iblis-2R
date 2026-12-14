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

void sub_0000000140B1DD10(void* pObject);   // 0x0000000140B1DD10

struct Link_140B1E280
{
    Link_140B1E280* pPrevLink;   // 0x00
    Link_140B1E280* pNext;       // 0x08, tagged: bit 0 set or null means the masked value is the link itself

    Link_140B1E280* NextLink()
    {
        unsigned long long nNext = (unsigned long long)pNext;
        if ((nNext & 1) || !nNext)
            return (Link_140B1E280*)(nNext & ~1ull);
        return (Link_140B1E280*)(nNext + (int)((int)(unsigned long long)this - (int)(unsigned long long)pPrevLink->pNext));
    }

    void Unlink()
    {
        if (pPrevLink)
        {
            NextLink()->pPrevLink = pPrevLink;
            pPrevLink->pNext = pNext;
            pPrevLink = 0;
            pNext = 0;
        }
    }
};

struct Node_140B1E280
{
    Link_140B1E280 tLink;   // 0x00
    void* unk0x10;
    void* pChild;           // 0x18
};

// Releases the child at 0x18, unlinks the node from its list and frees it through the default allocator.
// 0x0000000140B1E280
Node_140B1E280* sub_0000000140B1E280(Node_140B1E280* pNode)
{
    sub_0000000140B1DD10(pNode->pChild);
    pNode->tLink.Unlink();
    GetAllocator()->Free(pNode);
    return pNode;
}
