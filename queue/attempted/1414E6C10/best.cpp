typedef void* (*Target_1414E6C10)();
Target_1414E6C10 sub_00000001414E6D20(void* pFrame, void* pEstablisher, int nCode);   // 0x00000001414E6D20
void* sub_00000001414E6D50();   // 0x00000001414E6D50

// 0x00000001414E6C10
void sub_00000001414E6C10(void* pFrame, void** ppEstablisher, int nCode)
{
    Target_1414E6C10 pfnTarget = sub_00000001414E6D20(pFrame, *ppEstablisher, nCode);
    pfnTarget();
    sub_00000001414E6D20(sub_00000001414E6D50(), *ppEstablisher, 2);
}
