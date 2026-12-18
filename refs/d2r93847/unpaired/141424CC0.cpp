// Logs "OnAuthenticatorNeeded Needs Implementation!" on the ""BGSLoginCallback"" channel (level 4) with its source position. Written from the disassembly.

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x0000000141424CC0
void sub_0000000141424CC0()
{
    sub_000000014123B050_Log("\"BGSLoginCallback\"", 4, "D2BackendServices\\src\\BGS\\BGSLoginCallback.cpp", 156, "OnAuthenticatorNeeded Needs Implementation!");
}
