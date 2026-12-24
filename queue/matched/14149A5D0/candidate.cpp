// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// 0x000000014149A5D0
void* sub_000000014149A5D0(void* pThis, void* pOut)
{
    sub_000000014005CDB0((String_1400357E0*)pOut, "Blizzard.Telemetry.Standard.Network.UdpQualitySample.Metric", 59);
    return pOut;
}
