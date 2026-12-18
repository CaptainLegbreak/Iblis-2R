void sub_0000000141A675B0(void* pObject);   // 0x0000000141A675B0

// 0x0000000141144620
void sub_0000000141144620(void** ppObject)
{
    if (*ppObject)
    {
        sub_0000000141A675B0(*ppObject);
        *ppObject = nullptr;
    }
}
