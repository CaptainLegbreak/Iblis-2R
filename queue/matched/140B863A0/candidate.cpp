struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

// Whether either of the client manager's two flags at +0x5089D0 / +0x5089D1 is set.
// 0x0000000140B863A0
bool sub_0000000140B863A0()
{
    const char* pManager = (const char*)((Manager*)sub_0000000140B8B7B0());
    return pManager[0x5089A1] || pManager[0x5089A0];
}
