// OnlineServices.cpp: logs "Overlay is hidden" (level 2) and runs 0x1413803D0.

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050
void sub_00000001413803D0();   // 0x00000001413803D0

// 0x00000001400BDBC0
void sub_00000001400BDBC0()
{
    sub_000000014123B050_Log("OnlineServices", 2, "D2Client\\src\\Game\\OnlineServices.cpp", 381, "Overlay is hidden");
    sub_00000001413803D0();
}
