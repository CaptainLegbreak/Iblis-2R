// Hands a copy of the 8-byte handle at +0x8 to 0x140E0FD60 (by address).

struct sub_0000000140E19B70_Object
{
    char _unk0x00[0x8];
    void* hHandle;                                   // +0x8
};

int sub_0000000140E0FD60(void** phHandle);   // 0x0000000140E0FD60

// 0x0000000140E19B70
int sub_0000000140E19B70(sub_0000000140E19B70_Object* pObject)
{
    void* hHandle = pObject->hHandle;
    return sub_0000000140E0FD60(&hHandle);
}
