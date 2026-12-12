struct View_14005EF40 { const char* p; unsigned long long n; };

void sub_000000014005CDA0(void* pOut, const void* p, unsigned long long n); // 0x000000014005CDA0

// 0x000000014005EF40
void* sub_000000014005EF40(void* pOut, const View_14005EF40* pView)
{
    sub_000000014005CDA0(pOut, pView->p, pView->n);
    return pOut;
}
