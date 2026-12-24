struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Node_1400D1160 {
    void* p0;
    Node_1400D1160* pNext;
};

struct Owner_1400D1160 {
    unsigned char reserved[0x78];
    Node_1400D1160* pHead;
};

extern _RTL_SRWLOCK g_0000000141D22E68;   // 0x0000000141D22E68
extern sub_0000000140B4D810_Object g_0000000141D22DD0;   // 0x0000000141D22DD0
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

// 0x00000001400D1160
void sub_00000001400D1160(Owner_1400D1160* pOwner)
{
    Node_1400D1160* pNode = pOwner->pHead;
    while (pNode) {
        Node_1400D1160* pNext = pNode->pNext;
        AcquireSRWLockExclusive(&g_0000000141D22E68);
        sub_0000000140B4DDE0(&g_0000000141D22DD0, (char*)pNode);
        ReleaseSRWLockExclusive(&g_0000000141D22E68);
        pNode = pNext;
    }
    pOwner->pHead = 0;
}
