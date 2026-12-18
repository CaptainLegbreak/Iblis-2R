// Logs "ClientTradeEventGlobal" on the ""trade.cpp"" channel (level 3) with its source position. Written from the disassembly.

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001401EDD60
void sub_00000001401EDD60()
{
    sub_000000014123B050_Log("\"trade.cpp\"", 3, "D2Client\\src\\UI\\trade.cpp", 1558, "ClientTradeEventGlobal");
}
