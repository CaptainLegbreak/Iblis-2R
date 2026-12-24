// 0x00000001409AE280
#include <atomic>

struct Half_1409AE280
{
    void* p0;
    void* p1;
};

struct Payload_1409AE280
{
    Half_1409AE280 a;
    Half_1409AE280 b;
};

struct Node_1409AE280
{
    Node_1409AE280* pNext;     // +0x00
    void* p08;                 // +0x08
    Payload_1409AE280 tData;   // +0x10
    char pad30[0x14];          // +0x30
    int nState;                // +0x44
};

struct Owner_1409AE280
{
    char pad[0xE0];
    std::atomic<Node_1409AE280*> pHead;   // +0xE0
};

void sub_00000001409A4740(Owner_1409AE280* pOwner, void* pData);   // 0x00000001409A4740

// 0x00000001409AE280
void sub_00000001409AE280(Owner_1409AE280* pOwner)
{
    Node_1409AE280* pExpected = pOwner->pHead.load(std::memory_order_relaxed);
    Node_1409AE280* pList;
    do
    {
        pList = pExpected;
        if (!pList)
            return;
    } while (!pOwner->pHead.compare_exchange_weak(pExpected, nullptr));

    do
    {
        Node_1409AE280* pNode = pList;
        pList = pList->pNext;
        pNode->pNext = nullptr;
        sub_00000001409A4740(pOwner, pNode->tData.a.p1);
        pNode->nState = 0;
        pNode->tData.a = Half_1409AE280{};
        pNode->tData.b = Half_1409AE280{};

        Node_1409AE280* pOld = pOwner->pHead.load(std::memory_order_relaxed);
        do
        {
            pNode->pNext = pOld;
        } while (!pOwner->pHead.compare_exchange_weak(pOld, pNode));
    } while (pList);
}
