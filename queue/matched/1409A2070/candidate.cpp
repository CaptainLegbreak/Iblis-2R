// 0x00000001409A2070  lane 2r-djd1
// Destructor: destroys the three 0x10-byte entries at +0x28 (last first), then detaches every node still linked into
// the intrusive list at +0x10 and leaves the list empty.
struct Entry_1409A2070
{
    ~Entry_1409A2070();   // 0x0000000140819EC0
    void* p00;
    void* p08;
};

struct ListNode_1409A2070
{
    ListNode_1409A2070* pNext;
    ListNode_1409A2070* pPrev;
};

struct List_1409A2070
{
    ListNode_1409A2070 tHead;

    ~List_1409A2070()
    {
        ListNode_1409A2070* pNode = tHead.pNext;
        while (pNode != &tHead)
        {
            ListNode_1409A2070* pNext = pNode->pNext;
            pNode->pNext = pNode;
            pNode->pPrev = pNode;
            pNode = pNext;
        }
        tHead.pPrev = &tHead;
        tHead.pNext = &tHead;
    }
};

struct Object_1409A2070
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    List_1409A2070 tList;                       // 0x10
    void* p20;                                  // 0x20
    Entry_1409A2070 aEntries[3];                // 0x28
    ~Object_1409A2070();
};

// 0x00000001409A2070
Object_1409A2070::~Object_1409A2070()
{
}
