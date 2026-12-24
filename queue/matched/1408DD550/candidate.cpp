struct WeakDesc;
void sub_00000001408DD0D0(const char** pszPath, const WeakDesc& tFile, int nResult);   // 0x00000001408DD0D0

// 0x00000001408DD550
void sub_00000001408DD550(char* p1, void* p2, int* p3)
{
    sub_00000001408DD0D0((const char**)(p1 + 0x8), *(const WeakDesc*)p2, *p3);
}
