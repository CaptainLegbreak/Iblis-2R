struct Filter_14143F280;
void sub_000000014143F280(Filter_14143F280* pThis, int nLevel, const char* szText);   // 0x000000014143F280

// 0x000000014143B2F0
bool sub_000000014143B2F0(void* pSsl)
{
    sub_000000014143F280((Filter_14143F280*)pSsl, 1, "This does not allow client to initiate renegotiation.");
    return false;
}
