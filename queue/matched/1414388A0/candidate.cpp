typedef void (*FreeHook_1414388A0)(void* pContext, void* pMemory);
extern FreeHook_1414388A0 g_0000000141F68458; // 0x141F68458
extern void* g_0000000141F68450; // 0x141F68450
extern const char g_00000001416EC0E8[]; // 0x1416EC0E8
void sub_000000014157AA04(void* pMemory); // 0x14157AA04
// iblis: differs it frees the pointer passed in rcx (the fallback when no free hook is set), so it takes that pointer

inline void Free_1414388A0(void* pMemory)
{
    if (pMemory == g_00000001416EC0E8)
        return;
    if (g_0000000141F68458)
        g_0000000141F68458(g_0000000141F68450, pMemory);
    else
        sub_000000014157AA04(pMemory);
}

struct ListA_1414388A0 { void* p00; ListA_1414388A0* pNext; };
struct ListB_1414388A0 { void* p00; void* p08; ListB_1414388A0* pNext; };
struct Object_1414388A0
{
    void* pData;                // 0x00
    char unk0x08[0x30];
    ListA_1414388A0* pListA;    // 0x38
    ListB_1414388A0* pListB;    // 0x40
};

// 0x1414388A0
void sub_00000001414388A0(Object_1414388A0* pObject)
{
    if (!pObject)
        return;
    Free_1414388A0(pObject->pData);
    for (ListA_1414388A0* p = pObject->pListA; p;) {
        ListA_1414388A0* pNext = p->pNext;
        Free_1414388A0(p);
        p = pNext;
    }
    for (ListB_1414388A0* p = pObject->pListB; p;) {
        ListB_1414388A0* pNext = p->pNext;
        Free_1414388A0(p);
        p = pNext;
    }
    Free_1414388A0(pObject);
}
