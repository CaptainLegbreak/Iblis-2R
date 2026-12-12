// 0x00000001408CCE90
char* sub_00000001408CCE90(char* pThis)
{
    *(void**)(pThis + 0x10) = nullptr;
    return pThis;
}
