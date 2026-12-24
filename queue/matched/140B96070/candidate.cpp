void sub_0000000140B92490(int nResult, void* pContext, const char* szSuccess, const char* szFailure);   // 0x0000000140B92490

// 0x0000000140B96070
void sub_0000000140B96070(void* pThis, int* pResult, void* pContext)
{
    sub_0000000140B92490(*pResult, pContext, "D2CommandsFriendsResponseRemove", "D2CommandsFriendsResponseRemoveFailed");
}
