// Hands a copy of the 8-byte handle at +0x8 to 0x140E08AF0 (by address).

struct sub_0000000140E19550_Object
{
    char _unk0x00[0x8];
    void* hHandle;                                   // +0x8
};

int sub_0000000140E08AF0(void** phHandle);   // 0x0000000140E08AF0

// 0x0000000140E19550
int sub_0000000140E19550(sub_0000000140E19550_Object* pObject)
{
    void* hHandle = pObject->hHandle;
    return sub_0000000140E08AF0(&hHandle);
}
