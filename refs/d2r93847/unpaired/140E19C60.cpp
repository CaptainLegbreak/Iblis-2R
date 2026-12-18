// Hands a copy of the 8-byte handle at +0x8 to 0x140E11550 (by address).

struct sub_0000000140E19C60_Object
{
    char _unk0x00[0x8];
    void* hHandle;                                   // +0x8
};

int sub_0000000140E11550(void** phHandle);   // 0x0000000140E11550

// 0x0000000140E19C60
int sub_0000000140E19C60(sub_0000000140E19C60_Object* pObject)
{
    void* hHandle = pObject->hHandle;
    return sub_0000000140E11550(&hHandle);
}
