// 0x0000000140A14C80  lane 2r-djd1
// Destructor: destroys the three 0x10-byte entries at +0x28 (last first), then detaches every node still linked into
// the intrusive list at +0x10 and leaves the list empty.
struct Entry_140A14C80
{
    ~Entry_140A14C80();   // 0x000000014088B2C0
    void* p00;
    void* p08;
};

struct ListNode_140A14C80
{
    ListNode_140A14C80* pNext;
    ListNode_140A14C80* pPrev;
};

struct List_140A14C80
{
    ListNode_140A14C80 tHead;

    ~List_140A14C80()
    {
        ListNode_140A14C80* pNode = tHead.pNext;
        while (pNode != &tHead)
        {
            ListNode_140A14C80* pNext = pNode->pNext;
            pNode->pNext = pNode;
            pNode->pPrev = pNode;
            pNode = pNext;
        }
        tHead.pPrev = &tHead;
        tHead.pNext = &tHead;
    }
};

struct Object_140A14C80
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    List_140A14C80 tList;                       // 0x10
    void* p20;                                  // 0x20
    Entry_140A14C80 aEntries[3];                // 0x28
    ~Object_140A14C80();
};

// 0x0000000140A14C80
Object_140A14C80::~Object_140A14C80()
{
}
