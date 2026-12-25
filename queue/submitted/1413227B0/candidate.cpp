#include <atomic>
struct Item_1413227B0
{
    void* p00;                              // 0x00
    unsigned long long nSize;               // 0x08
    void* pTag;                             // 0x10
    void* pData;                            // 0x18
    char aBuffer[1];                        // 0x20
};
struct Source_141321F90
{
    virtual void Slot0();
    virtual Item_1413227B0* Acquire(unsigned long long nSize);
    virtual void Release(void* pItem);
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual int Send(const void* pData, unsigned int nSize, int nFlag);
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern std::atomic<bool> g_0000000141D205DA;   // 0x0000000141D205DA
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
struct List_141321B80;
struct Node_141321B80;
extern char g_0000000141DCE2A0[];   // 0x0000000141DCE2A0
void sub_0000000141321B80(List_141321B80* pList, Node_141321B80* pNode);   // 0x0000000141321B80

// Sends up to 0x10000 bytes; when the source is busy (8) they are copied and wait in the queue.
// 0x00000001413227B0
bool sub_00000001413227B0(void* pUnused, const void* pData, unsigned int nSize)
{
    if (nSize > 0x10000 || !g_0000000141D205DA)
        return false;
    int nResult = g_0000000141D21388->Send(pData, nSize, 0);
    if (nResult)
    {
        if (nResult != 8)
            return false;
        Item_1413227B0* pItem = g_0000000141D21388->Acquire(nSize + 0x20ull);
        if (!pItem)
            return false;
        pItem->nSize = nSize;
        pItem->pData = pItem->aBuffer;
        pItem->p00 = nullptr;
        memcpy(pItem->pData, pData, nSize);
        sub_0000000141321B80(reinterpret_cast<List_141321B80*>(g_0000000141DCE2A0), reinterpret_cast<Node_141321B80*>(pItem));
    }
    return true;
}
