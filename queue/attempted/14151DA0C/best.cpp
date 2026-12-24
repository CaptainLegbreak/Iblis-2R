void sub_00000001412CD220(void* pStream, int nState);   // 0x00000001412CD220

// 0x000000014151DA0C
void* sub_000000014151DA0C(void*, char* pFrame)
{
    char* pStream = *(char**)(pFrame + 0x70);
    sub_00000001412CD220(pStream + *(int*)(*(char**)pStream + 4), *(int*)(pStream + *(int*)(*(char**)pStream + 4) + 0x10) | 4);
    return nullptr;
}
