struct sub_0000000140F9E2F0_Args
{
    void* p0;           char pad0x08[0x08];
    void* p1;           char pad0x18[0x08];
    void* p2;           char pad0x28[0x08];
    void* p3;           char pad0x38[0x08];
    void* p4;           char pad0x48[0x08];
    int n5;             char pad0x54[0x0C];
    void* p6;           char pad0x68[0x08];
    void* p7;           // 0x70
};

typedef void (*sub_0000000140F9E2F0_Function)(void*, void*, void*, void*, void*, int, void*, void*);

// 0x0000000140F9E2F0
void sub_0000000140F9E2F0(sub_0000000140F9E2F0_Args* pArgs, void* pUnused, sub_0000000140F9E2F0_Function pfnCall)
{
    pfnCall(pArgs->p0, pArgs->p1, pArgs->p2, pArgs->p3, pArgs->p4, pArgs->n5, pArgs->p6, pArgs->p7);
}
