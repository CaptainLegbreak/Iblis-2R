// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// 0x0000000141431280
void* sub_0000000141431280(void* pThis, void* pOut)
{
    sub_000000014005CDA0((String_140035890*)pOut, "Blizzard.Telemetry.Fenway.D2RServices.NetworkLatencyEndpointInfo", 64);
    return pOut;
}
