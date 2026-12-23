// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// 0x000000014140DC20
void* sub_000000014140DC20(void* pThis, void* pOut)
{
    sub_000000014005CDA0((String_140035890*)pOut, "classic.protocol.v1.lobby.SendChatMessageRequest", 48);
    return pOut;
}
