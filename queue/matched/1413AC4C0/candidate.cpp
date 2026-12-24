struct Filter_1413B03F0;
void sub_00000001413B03F0(Filter_1413B03F0* pThis, int nLevel, const char* szText);   // 0x00000001413B03F0

// 0x00000001413AC4C0
bool sub_00000001413AC4C0(void* pSsl)
{
    sub_00000001413B03F0((Filter_1413B03F0*)pSsl, 1, "This does not allow client to initiate renegotiation.");
    return false;
}
