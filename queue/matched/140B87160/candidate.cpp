struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct AccountStorage_140B927D0;
unsigned int sub_0000000140B927D0(AccountStorage_140B927D0* pThis);   // 0x0000000140B927D0

// 0x0000000140B87160
int sub_0000000140B87160()
{
    switch (sub_0000000140B927D0((AccountStorage_140B927D0*)((char*)((Manager*)sub_0000000140B8B7B0()) + 0x5089B0)))
    {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        return 0;
    }
}
