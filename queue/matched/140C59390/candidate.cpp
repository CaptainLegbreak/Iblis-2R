// Sends the "second flag set" request to the manager's subsystem.

struct Flags
{
    bool bFirst;
    bool bSecond;
};

struct Subsystem;
struct Manager
{
    unsigned char pad0[0x50B5F0];
    unsigned char aSubsystem[1];
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C28AF0(Subsystem* pSubsystem, const Flags* pFlags);   // 0x0000000140C28AF0

// 0x0000000140C59390
void sub_0000000140C59390(int nUnused)
{
    Manager* pManager = ((Manager*)sub_0000000140C062C0());
    Flags flags;
    flags.bFirst = false;
    flags.bSecond = true;
    sub_0000000140C28AF0(reinterpret_cast<Subsystem*>(pManager->aSubsystem), &flags);
}
