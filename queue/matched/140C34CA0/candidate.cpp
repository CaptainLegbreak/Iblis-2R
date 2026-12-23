struct Subsystem_140C2F990;

struct Manager
{
    char pad0[0x508578];
    Subsystem_140C2F990* tSubsystem;
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
int sub_0000000140C2ECF0(void* pSubsystem);   // 0x0000000140C2ECF0

// 0x0000000140C34CA0
bool sub_0000000140C34CA0()
{
    int nState = sub_0000000140C2ECF0(&((Manager*)sub_0000000140C062C0())->tSubsystem);
    if (nState == 1 || nState == 3 || nState == 4)
    {
        return false;
    }
    return true;
}
