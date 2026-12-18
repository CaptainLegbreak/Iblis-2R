// Forwards its arguments to 0x14111D9D0 for the object kept at +0x08, with 0 inserted as the fourth.

struct sub_000000014110D520_Object
{
    void* pVTable;                                   // +0x00
    void* pTarget;                                   // +0x08
};

int sub_000000014111D9D0(void* pTarget, void* pArg1, void* pArg2, int nArg3, void* pArg4);   // 0x000000014111D9D0

// 0x000000014110D520
int sub_000000014110D520(sub_000000014110D520_Object* pObject, void* pArg1, void* pArg2, void* pArg3)
{
    return sub_000000014111D9D0(pObject->pTarget, pArg1, pArg2, 0, pArg3);
}
