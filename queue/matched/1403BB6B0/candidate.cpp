struct _RTL_SRWLOCK
{
    void* Ptr;
};
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E156B0;   // 0x0000000141E156B0
extern _RTL_SRWLOCK g_0000000141E15748;   // 0x0000000141E15748
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

struct Node_1403BB6B0
{
    Node_1403BB6B0* pNext;   // 0x00
};

struct Obj_1403BB6B0
{
    char pad[0x168];
    Node_1403BB6B0* pHead;   // 0x168
    void* pTail;             // 0x170
};

// Puts every node of the object's list back into the global free pool under the pool lock, then empties the list.
// 0x00000001403BB6B0
void sub_00000001403BB6B0(Obj_1403BB6B0* pThis)
{
    Node_1403BB6B0* pNode = pThis->pHead;
    if (pNode)
    {
        do
        {
            Node_1403BB6B0* pCur = pNode;
            pNode = pNode->pNext;
            AcquireSRWLockExclusive(&g_0000000141E15748);
            sub_0000000140BC8180(&g_0000000141E156B0, reinterpret_cast<char*>(pCur));
            ReleaseSRWLockExclusive(&g_0000000141E15748);
        } while (pNode);
        pThis->pTail = nullptr;
        pThis->pHead = nullptr;
    }
}
