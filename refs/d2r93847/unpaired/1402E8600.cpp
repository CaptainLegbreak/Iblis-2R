// 0x00000001402E8600  D2Command\src\CommandDefinition.cpp
// D2R-only (D2Command): the base CommandDefinition::LoadAndRegister, which only logs that a derived class should
// have overridden it.

struct CommandDefinition
{
    void LoadAndRegister();
};

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001402E8600
void CommandDefinition::LoadAndRegister()
{
    sub_000000014123B050_Log("CommandDefinition", 4, "D2Command\\src\\CommandDefinition.cpp", 30, "LoadAndRegister is expected to be overridden by derived classes.  This object will not be able to load.");
}
