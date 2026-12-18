// Runs the object's virtual function at +0xA8, then 0x140A7CA50; always true.

struct sub_0000000140B28640_Object;

struct sub_0000000140B28640_VTable
{
    void* pfUnknown[0x15];                                            // +0x00
    void (*pfFunction)(sub_0000000140B28640_Object* pThis);          // +0xA8
};

struct sub_0000000140B28640_Object
{
    sub_0000000140B28640_VTable* pVTable;            // +0x00
};

bool sub_0000000140A7CA50(void* pObject);   // 0x0000000140A7CA50

// 0x0000000140B28640
bool sub_0000000140B28640(sub_0000000140B28640_Object* pObject)
{
    pObject->pVTable->pfFunction(pObject);
    sub_0000000140A7CA50(pObject);
    return true;
}
