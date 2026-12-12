struct Buffer_140E34D50
{
    unsigned char aData[0x40];   // 0x00
};

void sub_0000000140E29EA0(void* pSource, Buffer_140E34D50* pBuffer);   // 0x0000000140E29EA0
extern void (*g_0000000141999868)(void* pTarget, Buffer_140E34D50* pBuffer, void* pContext);   // 0x0000000141999868

// 0x0000000140E34D50
void sub_0000000140E34D50(void* pSource, void* pContext, void* pTarget)
{
    Buffer_140E34D50 tBuffer;
    sub_0000000140E29EA0(pSource, &tBuffer);
    g_0000000141999868(pTarget, &tBuffer, pContext);
}
