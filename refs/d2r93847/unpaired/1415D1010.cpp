// Closes the handle at +0x210 (0x1415AC3B0) and clears it; returns the close result, 0 without a handle. Written
// from the disassembly.

int sub_00000001415AC3B0(void* hObject);   // 0x00000001415AC3B0

struct sub_00000001415D1010_Object
{
    char _unk0x000[0x210];
    void* hHandle;                                   // +0x210
};

// 0x00000001415D1010
int sub_00000001415D1010(sub_00000001415D1010_Object* pObject)
{
    if (pObject->hHandle)
    {
        const int nResult = sub_00000001415AC3B0(pObject->hHandle);
        pObject->hHandle = nullptr;
        return nResult;
    }

    return 0;
}
