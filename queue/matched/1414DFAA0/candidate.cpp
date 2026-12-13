struct Tree;

struct Object_1414DFAA0
{
    char pad00[0x18];                       // 0x00
    char tList[0xA8];                       // 0x18
    char tTree0C0[0x50];                    // 0xC0
    char tTree110[0x50];                    // 0x110
    char tTree160[0x50];                    // 0x160
    char tTree1B0[0x50];                    // 0x1B0
};

void sub_00000001401046B0(Tree* pTree);   // 0x00000001401046B0
void sub_00000001414DFAF0(void* pList, void* pHead);   // 0x00000001414DFAF0

// 0x00000001414DFAA0
void sub_00000001414DFAA0(Object_1414DFAA0* pObject)
{
    sub_00000001401046B0((Tree*)pObject->tTree1B0);
    sub_00000001401046B0((Tree*)pObject->tTree160);
    sub_00000001401046B0((Tree*)pObject->tTree110);
    sub_00000001401046B0((Tree*)pObject->tTree0C0);
    sub_00000001414DFAF0(pObject->tList, *(void**)pObject->tList);
}
