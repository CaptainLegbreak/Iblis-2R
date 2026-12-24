typedef void (*FreeFn140A76ED0)(void* pContext, void* pMemory);
extern FreeFn140A76ED0 g_0000000141E791E8; // 0x141E791E8
extern void* g_0000000141E791E0; // 0x141E791E0
void sub_00000001414E8158(void* pMemory); // 0x1414E8158
// iblis: differs it frees the pointer passed in rcx (the fallback when no free hook is set), so it takes that pointer

inline void Free_1413A9A70(void* pMemory)
{
    if (pMemory == "")
        return;
    if (g_0000000141E791E8)
        g_0000000141E791E8(g_0000000141E791E0, pMemory);
    else
        sub_00000001414E8158(pMemory);
}

struct ListA_1413A9A70 { void* p00; ListA_1413A9A70* pNext; };
struct ListB_1413A9A70 { void* p00; void* p08; ListB_1413A9A70* pNext; };
struct Object_1413A9A70
{
    void* pData;                // 0x00
    char unk0x08[0x30];
    ListA_1413A9A70* pListA;    // 0x38
    ListB_1413A9A70* pListB;    // 0x40
};

// 0x1413A9A70
void sub_00000001413A9A70(Object_1413A9A70* pObject)
{
    if (!pObject)
        return;
    Free_1413A9A70(pObject->pData);
    for (ListA_1413A9A70* p = pObject->pListA; p;) {
        ListA_1413A9A70* pNext = p->pNext;
        Free_1413A9A70(p);
        p = pNext;
    }
    for (ListB_1413A9A70* p = pObject->pListB; p;) {
        ListB_1413A9A70* pNext = p->pNext;
        Free_1413A9A70(p);
        p = pNext;
    }
    Free_1413A9A70(pObject);
}
