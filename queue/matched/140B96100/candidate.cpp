void sub_0000000140B92490(int nResult, void* pContext, const char* szSuccess, const char* szFailure); // 0x0000000140B92490

// 0x0000000140B96100
void sub_0000000140B96100(void* pThis, int* pResult, void* pContext)
{
    sub_0000000140B92490(*pResult, pContext, "D2CommandsFriendsResponseAcceptedInvite", "D2CommandsFriendsResponseFailedToAcceptInvite");
}
