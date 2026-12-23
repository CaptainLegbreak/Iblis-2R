struct WeakDesc;
void sub_000000014094EA00(const char** pszPath, const WeakDesc& tFile, int nResult);   // 0x000000014094EA00

// 0x000000014094EE80
void sub_000000014094EE80(char* p1, void* p2, int* p3)
{
    sub_000000014094EA00((const char**)(p1 + 0x8), *(const WeakDesc*)p2, *p3);
}
