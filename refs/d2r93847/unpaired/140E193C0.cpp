// Hands a copy of the 8-byte handle at +0x08 to 0x140E07CB0 (by address).

struct sub_0000000140E193C0_Object
{
    void* pVTable;                                   // +0x00
    void* hHandle;                                   // +0x08
};

int sub_0000000140E07CB0(void** phHandle);   // 0x0000000140E07CB0

// 0x0000000140E193C0
int sub_0000000140E193C0(sub_0000000140E193C0_Object* pObject)
{
    void* hHandle = pObject->hHandle;
    return sub_0000000140E07CB0(&hHandle);
}
