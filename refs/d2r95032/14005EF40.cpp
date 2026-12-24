struct View_14005EF40 { const char* p; unsigned long long n; };

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// 0x000000014005EF40
void* sub_000000014005EF40(void* pOut, const View_14005EF40* pView)
{
    sub_000000014005CDA0((String_140035890*)pOut, (const char*)pView->p, pView->n);
    return pOut;
}
