typedef void* (*Target_141575250)();
Target_141575250 sub_0000000141575360(void* pFrame, void* pEstablisher, int nCode);   // 0x0000000141575360
void* sub_0000000141575390();   // 0x0000000141575390

// 0x0000000141575250
void sub_0000000141575250(void* pFrame, void** ppEstablisher, int nCode)
{
    Target_141575250 pfnTarget = sub_0000000141575360(pFrame, *ppEstablisher, nCode);
    pfnTarget();
    sub_0000000141575360(sub_0000000141575390(), *ppEstablisher, 2);
}
