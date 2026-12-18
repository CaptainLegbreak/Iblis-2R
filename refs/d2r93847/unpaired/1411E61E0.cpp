// Drops a reference (+0x10); on the last one frees the node list at +0x00 (0x1411F1E10) and the object through the
// free hook 0x1428867E8. Written from the disassembly.

typedef void (*sub_00000001411D3590_FreeFunc)(void* pMemory);

struct sub_00000001411E61E0_Object
{
    void* pList;                                     // +0x00
    char _unk0x08[0x8];
    int nRefCount;                                   // +0x10
};

extern sub_00000001411D3590_FreeFunc g_00000001428867E8;   // 0x00000001428867E8
void sub_00000001411F1E10(void* pList);   // 0x00000001411F1E10

// 0x00000001411E61E0
void sub_00000001411E61E0(sub_00000001411E61E0_Object* pObject)
{
    if (--pObject->nRefCount == 0)
    {
        sub_00000001411F1E10(pObject->pList);
        g_00000001428867E8(pObject);
    }
}
