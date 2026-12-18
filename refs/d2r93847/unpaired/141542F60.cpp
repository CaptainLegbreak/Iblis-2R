void sub_0000000140078D20_DeleteLock(bool bValue);   // 0x0000000140078D20
// iblis: differs 0x140078D20 is a folded body shared by several functions; this caller passes a bool in cl
void sub_000000014087C4E0(void* pObject);   // 0x000000014087C4E0
extern bool g_0000000143BBEBE4;   // 0x0000000143BBEBE4

// 0x0000000141542F60
void sub_0000000141542F60(void* pObject)
{
    g_0000000143BBEBE4 = false;
    sub_0000000140078D20_DeleteLock(true);
    sub_000000014087C4E0(pObject);
}
