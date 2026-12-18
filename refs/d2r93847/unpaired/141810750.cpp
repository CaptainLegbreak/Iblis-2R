// Opens the handle at +0x08 from +0x00 (0x1419691D0); true when it was opened or when nothing was needed (the out
// size is 0). Written from the disassembly.

struct sub_0000000141810750_Object
{
    void* pSource;                                   // +0x00
    void* pHandle;                                   // +0x08
};

void* sub_00000001419691D0(void* pSource, int nFlags, unsigned long long* pSize);   // 0x00000001419691D0

// 0x0000000141810750
bool sub_0000000141810750(sub_0000000141810750_Object* pObject)
{
    unsigned long long nSize;
    pObject->pHandle = sub_00000001419691D0(pObject->pSource, 0, &nSize);
    return pObject->pHandle || !nSize;
}
