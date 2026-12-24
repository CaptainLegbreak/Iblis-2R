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

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140BADC00(Subsystem* pSubsystem, const Flags* pFlags);   // 0x0000000140BADC00

// 0x0000000140BDDF90
void sub_0000000140BDDF90(int nUnused)
{
    Manager* pManager = ((Manager*)sub_0000000140B8B7B0());
    Flags flags;
    flags.bFirst = false;
    flags.bSecond = true;
    sub_0000000140BADC00(reinterpret_cast<Subsystem*>(pManager->aSubsystem), &flags);
}
