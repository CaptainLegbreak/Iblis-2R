// Logs "CChannelHandler::_OnSessionDestroyed: Membership subscription ended." on the ""bgs_client"" channel (level 2) with its source position. Written from the disassembly.

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001417952D0
void sub_00000001417952D0()
{
    sub_000000014123B050_Log("\"bgs_client\"", 2, "D2BGS\\src\\Client\\CChannelHandler.cpp", 270, "CChannelHandler::_OnSessionDestroyed: Membership subscription ended.");
}
