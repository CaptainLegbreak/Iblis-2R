struct WeakDesc;
void sub_000000014094F1C0(const char** pszPath, const WeakDesc& tFile, int nResult);   // 0x000000014094F1C0

// 0x0000000140950430
void sub_0000000140950430(char* p1, void* p2, int* p3)
{
    sub_000000014094F1C0((const char**)(p1 + 0x8), *(const WeakDesc*)p2, *p3);
}
