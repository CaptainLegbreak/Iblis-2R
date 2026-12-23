struct Manager;
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct AccountStorage_140C0D4A0;
unsigned int sub_0000000140C0D4A0(AccountStorage_140C0D4A0* pThis);   // 0x0000000140C0D4A0

// 0x0000000140C01D50
int sub_0000000140C01D50()
{
    switch (sub_0000000140C0D4A0((AccountStorage_140C0D4A0*)((char*)((Manager*)sub_0000000140C062C0()) + 0x5089B0)))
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
