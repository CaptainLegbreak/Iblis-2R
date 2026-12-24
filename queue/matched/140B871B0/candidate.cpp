struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140B92930(void* p, int n);   // 0x0000000140B92930

// 0x0000000140B871B0
void sub_0000000140B871B0(int nMode)
{
    int nValue = 0;
    switch (nMode)
    {
    case 0:
        nValue = 0;
        break;
    case 1:
        nValue = 1;
        break;
    case 2:
        nValue = 2;
        break;
    case 3:
        nValue = 3;
        break;
    }
    sub_0000000140B92930((char*)((Manager*)sub_0000000140B8B7B0()) + 0x5089B0, nValue);
}
