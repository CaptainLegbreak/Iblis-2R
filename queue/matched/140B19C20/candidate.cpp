typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Callbacks_140B19C20
{
    void* pfnSlot0;                    // 0x00
    void* pfnSlot1;                    // 0x08
    void* pfnSlot2;                    // 0x10
    void (*pfnRelease)(void* pData);   // 0x18
};

struct Node_140B19C20
{
    char pad0[0x18];
    void* pData;       // 0x18
    void* pNext;       // 0x20
};

// 0x0000000140B19C20
void sub_0000000140B19C20(Callbacks_140B19C20* pCallbacks, Node_140B19C20* pNode)
{
    if (pNode->pData)
    {
        pCallbacks->pfnRelease(pNode->pData);
        pNode->pData = nullptr;
    }
    pNode->pNext = nullptr;
    gpfn_00000001418A86E8(pNode);
}
