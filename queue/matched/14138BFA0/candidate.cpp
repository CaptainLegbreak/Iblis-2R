// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// 0x000000014138BFA0
void* sub_000000014138BFA0(void* pThis, void* pOut)
{
    sub_000000014005CDB0((String_1400357E0*)pOut, "classic.protocol.external.v1.spam_filter.SpamFilterMessageRequest", 65);
    return pOut;
}
