struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
struct sub_0000000140DB38F0_Object;

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
void sub_0000000140D81ED0(void* pQueue, sub_0000000140DB38F0_Object* pObject);   // 0x0000000140D81ED0

// A node of an intrusive circular list that carries one value.
struct ListNode_140D9BEA0
{
    ListNode_140D9BEA0* pNext;              // 0x00
    ListNode_140D9BEA0* pPrev;              // 0x08
    sub_0000000140DB38F0_Object* pValue;    // 0x10

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
        pValue = nullptr;
    }

    void InsertBefore(ListNode_140D9BEA0* pHead)
    {
        pPrev = pHead->pPrev;
        pNext = pHead;
        pHead->pPrev = this;
        pPrev->pNext = this;
    }
};

struct Owner_140D9BEA0
{
    char unk0x00[0x9158];
    ListNode_140D9BEA0 tPending;            // 0x9158
};

struct Handle_140D9BEA0
{
    char unk0x00[0x28];
    Owner_140D9BEA0* pOwner;                // 0x28
    char unk0x30[0x90 - 0x30];
    ListNode_140D9BEA0* pNode;              // 0x90
    sub_0000000140DB38F0_Object* pObject;   // 0x98

    int Release();
};

// Hands the object back: through its list node onto the owner's pending list, or straight to the queue when it has
// no node. Always returns 0.
// 0x0000000140D9BEA0
int Handle_140D9BEA0::Release()
{
    if (pObject)
    {
        if (pNode)
        {
            pNode->Unlink();
            pNode->pValue = pObject;
            pNode->InsertBefore(&pOwner->tPending);
            pNode = nullptr;
            pObject = nullptr;
            return 0;
        }
        sub_0000000140D81ED0(g_0000000141998658->pSettings, pObject);
        pObject = nullptr;
    }
    return 0;
}
