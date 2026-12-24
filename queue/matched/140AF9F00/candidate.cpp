struct Callback_B69270;
void sub_0000000140AEF300(Callback_B69270*p,void*,const char*text,void*,float ratio);   // 0x0000000140AEF300

// 0x0000000140AF9F00
void sub_0000000140AF9F00(int nRetry, void* pMetrics, void* pUnused, void* pTags)
{
    const char* szName;
    switch (nRetry)
    {
    case 1:
        szName = "dynamic_container.structured_exception.in_page_error.retry_1_succeeded";
        break;
    case 2:
        szName = "dynamic_container.structured_exception.in_page_error.retry_2_succeeded";
        break;
    default:
        return;
    }
    sub_0000000140AEF300((Callback_B69270*)pMetrics, pMetrics, szName, pTags, 1.0f);
}
