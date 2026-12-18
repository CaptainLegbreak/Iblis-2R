// Hands a copy of the 8-byte handle at +0x8 to 0x140E0B9F0 (by address).

struct sub_0000000140E19730_Object
{
    char _unk0x00[0x8];
    void* hHandle;                                   // +0x8
};

int sub_0000000140E0B9F0(void** phHandle);   // 0x0000000140E0B9F0

// 0x0000000140E19730
int sub_0000000140E19730(sub_0000000140E19730_Object* pObject)
{
    void* hHandle = pObject->hHandle;
    return sub_0000000140E0B9F0(&hHandle);
}
