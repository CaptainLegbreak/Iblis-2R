// 0x000000014137C0A0  (D2R-only)
// True unless the client flag at +0x1E5F is set and the record's check (0x14139DDC0) fails. Written from the
// disassembly.

struct D2ClientGlobalsStrc
{
    unsigned char pad0000[0x1E5F];
    bool bFlag1E5F;                                    // +0x1E5F
};

struct sub_000000014139DC70_Record;

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
bool sub_000000014139DDC0(sub_000000014139DC70_Record* pRecord);   // 0x000000014139DDC0
// iblis: differs the original tests its result (test al, al)

// 0x000000014137C0A0
bool sub_000000014137C0A0()
{
    return !sub_0000000140076010_GetClientGlobals()->bFlag1E5F || sub_000000014139DDC0(sub_000000014139DC70());
}
