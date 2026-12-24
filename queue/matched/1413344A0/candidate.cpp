// Written by port/gen2.py from the disassembly.

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// 0x00000001413344A0
void* sub_00000001413344A0(void* pThis, void* pOut)
{
    sub_000000014005CDB0((String_1400357E0*)pOut, "classic.protocol.external.v1.generic_resource.GenericResourceRequest", 68);
    return pOut;
}
