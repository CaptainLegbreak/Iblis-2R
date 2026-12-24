struct Tree;

struct Object_141451470
{
    char pad00[0x18];                       // 0x00
    char tList[0xA8];                       // 0x18
    char tTree0C0[0x50];                    // 0xC0
    char tTree110[0x50];                    // 0x110
    char tTree160[0x50];                    // 0x160
    char tTree1B0[0x50];                    // 0x1B0
};

void sub_00000001400E8000(Tree* pTree);   // 0x00000001400E8000
void sub_00000001414514C0(void* pList, void* pHead);   // 0x00000001414514C0

// 0x0000000141451470
void sub_0000000141451470(Object_141451470* pObject)
{
    sub_00000001400E8000((Tree*)pObject->tTree1B0);
    sub_00000001400E8000((Tree*)pObject->tTree160);
    sub_00000001400E8000((Tree*)pObject->tTree110);
    sub_00000001400E8000((Tree*)pObject->tTree0C0);
    sub_00000001414514C0(pObject->tList, *(void**)pObject->tList);
}
