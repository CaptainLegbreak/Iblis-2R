typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Callbacks_140B93B90
{
    void* pfnSlot0;                    // 0x00
    void* pfnSlot1;                    // 0x08
    void* pfnSlot2;                    // 0x10
    void (*pfnRelease)(void* pData);   // 0x18
};

struct Node_140B93B90
{
    char pad0[0x18];
    void* pData;       // 0x18
    void* pNext;       // 0x20
};

// 0x0000000140B93B90
void sub_0000000140B93B90(Callbacks_140B93B90* pCallbacks, Node_140B93B90* pNode)
{
    if (pNode->pData)
    {
        pCallbacks->pfnRelease(pNode->pData);
        pNode->pData = nullptr;
    }
    pNode->pNext = nullptr;
    gpfn_0000000141997548(pNode);
}
