typedef void (*PFN_sub_0000000140759B60)(void*, void*, void*, void*);
extern PFN_sub_0000000140759B60 DeleteCriticalSection;   // 0x000000014154EA40

// 0x0000000140759B60
void sub_0000000140759B60(char* pThis, void* p2, void* p3, void* p4)
{
    DeleteCriticalSection(pThis + 16, p2, p3, p4);
}
