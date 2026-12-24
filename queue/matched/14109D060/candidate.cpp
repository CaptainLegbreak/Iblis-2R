struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Object14108FE20;
void sub_000000014108FE20(Object14108FE20* pObject);   // 0x000000014108FE20

struct sub_000000014109D060_Obj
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
// 0x000000014109D060
void sub_000000014109D060(sub_000000014109D060_Obj* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    *(const void* volatile*)&pThis->pMemberVtbl = (const void*)g_00000001416DE3E8;
    sub_0000000140A02FE0(pThis->aMember);
    *(const void* volatile*)&pThis->pMemberVtbl = (const void*)((char*)g_000000014167F0C8);
    sub_000000014108FE20((Object14108FE20*)pThis);
}
