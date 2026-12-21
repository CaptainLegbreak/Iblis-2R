// 0x0000000140A20E90
#include <atomic>

struct Half_140A20E90
{
    void* p0;
    void* p1;
};

struct Payload_140A20E90
{
    Half_140A20E90 a;
    Half_140A20E90 b;
};

struct Node_140A20E90
{
    Node_140A20E90* pNext;     // +0x00
    void* p08;                 // +0x08
    Payload_140A20E90 tData;   // +0x10
    char pad30[0x14];          // +0x30
    int nState;                // +0x44
};

struct Owner_140A20E90
{
    char pad[0xE0];
    std::atomic<Node_140A20E90*> pHead;   // +0xE0
};

void sub_0000000140A17350(Owner_140A20E90* pOwner, void* pData);   // 0x0000000140A17350

// 0x0000000140A20E90
void sub_0000000140A20E90(Owner_140A20E90* pOwner)
{
    Node_140A20E90* pExpected = pOwner->pHead.load(std::memory_order_relaxed);
    Node_140A20E90* pList;
    do
    {
        pList = pExpected;
        if (!pList)
            return;
    } while (!pOwner->pHead.compare_exchange_weak(pExpected, nullptr));

    do
    {
        Node_140A20E90* pNode = pList;
        pList = pList->pNext;
        pNode->pNext = nullptr;
        sub_0000000140A17350(pOwner, pNode->tData.a.p1);
        pNode->nState = 0;
        pNode->tData.a = Half_140A20E90{};
        pNode->tData.b = Half_140A20E90{};

        Node_140A20E90* pOld = pOwner->pHead.load(std::memory_order_relaxed);
        do
        {
            pNode->pNext = pOld;
        } while (!pOwner->pHead.compare_exchange_weak(pOld, pNode));
    } while (pList);
}
