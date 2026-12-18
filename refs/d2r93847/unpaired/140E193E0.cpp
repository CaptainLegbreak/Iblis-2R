// Hands a copy of the 8-byte handle at +0x8 to 0x140E08490 (by address).

struct sub_0000000140E193E0_Object
{
    char _unk0x00[0x8];
    void* hHandle;                                   // +0x8
};

int sub_0000000140E08490(void** phHandle);   // 0x0000000140E08490

// 0x0000000140E193E0
int sub_0000000140E193E0(sub_0000000140E193E0_Object* pObject)
{
    void* hHandle = pObject->hHandle;
    return sub_0000000140E08490(&hHandle);
}
