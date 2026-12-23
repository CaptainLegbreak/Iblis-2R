struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

// Whether either of the client manager's two flags at +0x5089D0 / +0x5089D1 is set.
// 0x0000000140C00F90
bool sub_0000000140C00F90()
{
    const char* pManager = (const char*)sub_0000000140C062C0();
    return pManager[0x5089D1] || pManager[0x5089D0];
}
