struct Subsystem_140BB4A30;

struct Manager
{
    char pad0[0x508578];
    Subsystem_140BB4A30* tSubsystem;
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
int sub_0000000140BB3DA0(void* pSubsystem);   // 0x0000000140BB3DA0

// 0x0000000140BB9C90
bool sub_0000000140BB9C90()
{
    int nState = sub_0000000140BB3DA0(&((Manager*)sub_0000000140B8B7B0())->tSubsystem);
    if (nState == 1 || nState == 3 || nState == 4)
    {
        return false;
    }
    return true;
}
