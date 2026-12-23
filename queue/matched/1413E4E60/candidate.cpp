// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// 0x00000001413E4E60
void* sub_00000001413E4E60(void* pThis, void* pOut)
{
    sub_000000014005CDA0((String_140035890*)pOut, "classic.protocol.external.v1.limited_time_event.SetLimitedTimeEventStatusResponse", 81);
    return pOut;
}
