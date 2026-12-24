// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// 0x0000000141356440
void* sub_0000000141356440(void* pThis, void* pOut)
{
    sub_000000014005CDB0((String_1400357E0*)pOut, "classic.protocol.external.v1.limited_time_event.SetLimitedTimeEventStatusResponse", 81);
    return pOut;
}
