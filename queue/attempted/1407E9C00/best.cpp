typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

struct Owner_1407ECDB0;
void sub_00000001407ECDB0(Owner_1407ECDB0* pOwner, unsigned long long nNode);   // 0x00000001407ECDB0

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141755E98[];   // 0x0000000141755E98

inline void* AllocateMemory_1407E9C00(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct List_1407E9C00
{
    char pad00[0x8];
    void* pHead;                            // 0x08
};

struct Pair_1407E9C00
{
    void* pFirst;
    void* pSecond;
    Pair_1407E9C00() : pFirst(nullptr), pSecond(nullptr) {}
};

// The node's payload.
struct Payload_1407E9C00
{
    int n00;                                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    int n50;                                // 0x50
    void* p58;                              // 0x58
    Pair_1407E9C00* pPair;                  // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    Pair_1407E9C00 tPair;                   // 0x80

    Payload_1407E9C00() : pPair(&tPair) {}

    void Clear()
    {
        n00 = 0;
        p08 = nullptr;
        p10 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        n50 = 0;
        p58 = nullptr;
        p70 = nullptr;
        p78 = nullptr;
        p48 = nullptr;
    }
};

struct NodeBase_1407E9C00
{
    const void* pVtbl;                      // 0x00
    int nKind;                              // 0x08
    void* pArg10;                           // 0x10
    Payload_1407E9C00* pPayload;            // 0x18
    List_1407E9C00* pList;                  // 0x20
    int nIndex;                             // 0x28
    void* pArg30;                           // 0x30
    void* pListHead;                        // 0x38

    NodeBase_1407E9C00(List_1407E9C00* pOwnerList, void* pSecond, void* pThird, Payload_1407E9C00* pData)
    {
        pVtbl = g_00000001417320E0;
        nKind = 0x8000000B;
        pArg10 = pThird;
        pPayload = pData;
        pList = pOwnerList;
        nIndex = -1;
        pArg30 = pSecond;
        pData->p48 = nullptr;
    }
};

struct Node_1407E9C00 : NodeBase_1407E9C00
{
    Payload_1407E9C00 tPayload;             // 0x40

    Node_1407E9C00(List_1407E9C00* pOwnerList, void* pSecond, void* pThird)
        : NodeBase_1407E9C00(pOwnerList, pSecond, pThird, &tPayload)
    {
        pVtbl = g_0000000141755E98;
        pListHead = pList ? pList->pHead : nullptr;
        tPayload.Clear();
    }
};

struct Creator_1407E9C00
{
    char pad00[0x20];
    List_1407E9C00* pList;                  // 0x20
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Creates a node on the creator's list (kind 0x8000000B) and hands it to the list's owner.
// 0x00000001407E9C00
Node_1407E9C00* sub_00000001407E9C00(Creator_1407E9C00* pCreator, void* pSecond, void* pThird)
{
    void* pMemory = AllocateMemory_1407E9C00(sizeof(Node_1407E9C00), 8);
    Node_1407E9C00* pNode = pMemory ? new (pMemory) Node_1407E9C00(pCreator->pList, pSecond, pThird) : nullptr;
    sub_00000001407ECDB0((Owner_1407ECDB0*)pCreator->pList, (unsigned long long)pNode);
    return pNode;
}
