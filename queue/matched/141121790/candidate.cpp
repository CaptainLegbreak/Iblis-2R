struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Object141114250;
void sub_0000000141114250(Object141114250* pObject);   // 0x0000000141114250

struct sub_0000000141121790_Obj
{
    char pad0[0x50];
    const void* pMemberVtbl;   // 0x50
    char aMember[0x10];   // 0x58
    char pad68[8];
    void* pData;   // 0x70
    char pad78[8];
    long long nCapacity;   // 0x80
};

// Member teardown: the string buffer, the inlined member at +0x50, then the rest.
// 0x0000000141121790
void sub_0000000141121790(sub_0000000141121790_Obj* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    *(const void* volatile*)&pThis->pMemberVtbl = (const void*)g_00000001417CBD98;
    sub_0000000140A7CCF0(pThis->aMember);
    *(const void* volatile*)&pThis->pMemberVtbl = (const void*)((char*)g_000000014176C5F0);
    sub_0000000141114250((Object141114250*)pThis);
}
