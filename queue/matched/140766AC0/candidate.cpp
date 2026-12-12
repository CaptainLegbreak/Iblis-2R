// Passes the pointer at +0x00 and the object itself to sub_000000014076A0B0.

struct sub_0000000140766AC0_Object
{
    void* pOwner;                   // +0x00
};

void sub_000000014076A0B0(void* pOwner, sub_0000000140766AC0_Object* pObject);   // 0x000000014076A0B0

// 0x0000000140766AC0
void sub_0000000140766AC0(sub_0000000140766AC0_Object* pObject)
{
    return sub_000000014076A0B0(pObject->pOwner, pObject);
}
