struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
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

struct Node_1400E8660 {
    void* p0;
    Node_1400E8660* pNext;
};

struct Owner_1400E8660 {
    unsigned char reserved[0x78];
    Node_1400E8660* pHead;
};

extern _RTL_SRWLOCK g_0000000141E120A8;   // 0x0000000141E120A8
extern sub_0000000140BC7BB0_Object g_0000000141E12010;   // 0x0000000141E12010
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

// 0x00000001400E8660
void sub_00000001400E8660(Owner_1400E8660* pOwner)
{
    Node_1400E8660* pNode = pOwner->pHead;
    while (pNode) {
        Node_1400E8660* pNext = pNode->pNext;
        AcquireSRWLockExclusive(&g_0000000141E120A8);
        sub_0000000140BC8180(&g_0000000141E12010, (char*)pNode);
        ReleaseSRWLockExclusive(&g_0000000141E120A8);
        pNode = pNext;
    }
    pOwner->pHead = 0;
}
