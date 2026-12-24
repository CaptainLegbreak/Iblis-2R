struct _RTL_SRWLOCK
{
    void* Ptr;
};
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D26430;   // 0x0000000141D26430
extern _RTL_SRWLOCK g_0000000141D264C8;   // 0x0000000141D264C8
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct Node_14036F980
{
    Node_14036F980* pNext;   // 0x00
};

struct Obj_14036F980
{
    char pad[0x168];
    Node_14036F980* pHead;   // 0x168
    void* pTail;             // 0x170
};

// Puts every node of the object's list back into the global free pool under the pool lock, then empties the list.
// 0x000000014036F980
void sub_000000014036F980(Obj_14036F980* pThis)
{
    Node_14036F980* pNode = pThis->pHead;
    if (pNode)
    {
        do
        {
            Node_14036F980* pCur = pNode;
            pNode = pNode->pNext;
            AcquireSRWLockExclusive(&g_0000000141D264C8);
            sub_0000000140B4DDE0(&g_0000000141D26430, reinterpret_cast<char*>(pCur));
            ReleaseSRWLockExclusive(&g_0000000141D264C8);
        } while (pNode);
        pThis->pTail = nullptr;
        pThis->pHead = nullptr;
    }
}
