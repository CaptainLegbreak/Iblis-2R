// Formats "%T." into a local 32-byte buffer (0x1402A31A0) and raises it as the errno error (0x14128A400, does not
// return). Written from the disassembly.

void sub_00000001402A31A0(char* szBuffer, const char* szFormat);   // 0x00000001402A31A0
[[noreturn]] void sub_000000014128A400(const char* szText);   // 0x000000014128A400
// iblis: differs the definition never returns (it ends in the noreturn 0x14128A420); callers see it as [[noreturn]]

// 0x000000014128B130
void sub_000000014128B130()
{
    char szBuffer[32];
    sub_00000001402A31A0(szBuffer, "%T.");
    sub_000000014128A400(szBuffer);
}
