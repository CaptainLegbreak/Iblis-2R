// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// 0x000000014141ADC0
void* sub_000000014141ADC0(void* pThis, void* pOut)
{
    sub_000000014005CDA0((String_140035890*)pOut, "classic.protocol.external.v1.spam_filter.SpamFilterMessageRequest", 65);
    return pOut;
}
