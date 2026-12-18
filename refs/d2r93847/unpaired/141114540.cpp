struct sub_0000000141114540_Self
{
    char _unk0x00[0x8];
    unsigned char nFlags;                            // +0x08
    char _unk0x09[0x3F];
    void* pObject;                                   // +0x48
};

void sub_0000000141A64A20(void* pObject);   // 0x0000000141A64A20

// 0x0000000141114540
void sub_0000000141114540(sub_0000000141114540_Self* pSelf)
{
    if (pSelf->nFlags & 0x20)
    {
        sub_0000000141A64A20(pSelf->pObject);
        pSelf->pObject = nullptr;
    }
}
