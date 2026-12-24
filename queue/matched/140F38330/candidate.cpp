void sub_0000000140F38620(char* pThis);   // 0x0000000140F38620
void sub_0000000140782400(void* pMember);   // 0x0000000140782400

// 0x0000000140F38330
bool sub_0000000140F38330(char* pThis)
{
    sub_0000000140F38620(pThis);
    sub_0000000140782400(pThis + 0x1B8);
    return true;
}
