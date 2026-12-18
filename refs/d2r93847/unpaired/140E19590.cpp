// Hands a copy of the 8-byte handle at +0x8 to 0x140E092D0 (by address).

struct sub_0000000140E19590_Object
{
    char _unk0x00[0x8];
    void* hHandle;                                   // +0x8
};

int sub_0000000140E092D0(void** phHandle);   // 0x0000000140E092D0

// 0x0000000140E19590
int sub_0000000140E19590(sub_0000000140E19590_Object* pObject)
{
    void* hHandle = pObject->hHandle;
    return sub_0000000140E092D0(&hHandle);
}
