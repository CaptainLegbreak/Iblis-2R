struct Buffer_140DB0A80
{
    unsigned char aData[0x40];   // 0x00
};

void sub_0000000140DA5BD0(void* pSource, Buffer_140DB0A80* pBuffer);   // 0x0000000140DA5BD0
extern void (*g_00000001418AA4E8)(void* pTarget, Buffer_140DB0A80* pBuffer, void* pContext);   // 0x00000001418AA4E8

// 0x0000000140DB0A80
void sub_0000000140DB0A80(void* pSource, void* pContext, void* pTarget)
{
    Buffer_140DB0A80 tBuffer;
    sub_0000000140DA5BD0(pSource, &tBuffer);
    g_00000001418AA4E8(pTarget, &tBuffer, pContext);
}
