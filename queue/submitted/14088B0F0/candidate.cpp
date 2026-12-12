void sub_000000014098C480(void* pData);   // 0x000000014098C480

// 0x000000014088B0F0
void sub_000000014088B0F0(char* pThis)
{
    void* pData = *(void**)pThis;
    if (pData)
    {
        sub_000000014098C480(pData);
    }
}
