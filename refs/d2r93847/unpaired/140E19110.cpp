// Hands a copy of the 8-byte handle at +0x08 to 0x140E03200 (by address).

struct sub_0000000140E19110_Object
{
    void* pVTable;                                   // +0x00
    void* hHandle;                                   // +0x08
};

int sub_0000000140E03200(void** phHandle);   // 0x0000000140E03200

// 0x0000000140E19110
int sub_0000000140E19110(sub_0000000140E19110_Object* pObject)
{
    void* hHandle = pObject->hHandle;
    return sub_0000000140E03200(&hHandle);
}
