// Calls the function at +0x40 of the table at +0x2E0 with the object and the caller's four other arguments;
// with a fifth argument on the stack the compiler keeps the table in r10 instead of rax.

struct sub_00000001409E1180_Object;

struct sub_00000001409E1180_Table
{
    void* pUnused[8];               // +0x00
    void (*pfnCallback)(sub_00000001409E1180_Object* pObject, void* pFirst, void* pSecond, void* pThird, void* pFourth);   // +0x40
};

struct sub_00000001409E1180_Object
{
    char unk0x00[0x2E0];
    sub_00000001409E1180_Table* pTable;   // +0x2E0
};

// 0x00000001409E1180
void sub_00000001409E1180(sub_00000001409E1180_Object* pObject, void* pFirst, void* pSecond, void* pThird, void* pFourth)
{
    return pObject->pTable->pfnCallback(pObject, pFirst, pSecond, pThird, pFourth);
}
