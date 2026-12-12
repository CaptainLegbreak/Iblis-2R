void sub_0000000141358570(void* pStream, int nState);   // 0x0000000141358570

// 0x00000001415AC0FC
void* sub_00000001415AC0FC(void*, char* pFrame)
{
    char* pStream = *(char**)(pFrame + 0x70);
    sub_0000000141358570(pStream + *(int*)(*(char**)pStream + 4), *(int*)(pStream + *(int*)(*(char**)pStream + 4) + 0x10) | 4);
    return nullptr;
}
