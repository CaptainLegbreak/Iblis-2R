// D2R-only: reports a fatal data initialization error with its code. Written from the disassembly.

struct Unk_1409E52C0_Error
{
    int nCode;     // +0x00
    bool bFatal;   // +0x04
};

void sub_00000001409E5180(const char* szTitle, const char* szMessage, const Unk_1409E52C0_Error& tError);   // 0x00000001409E5180

// 0x00000001409E52C0
void sub_00000001409E52C0(int nCode)
{
    sub_00000001409E5180("Initialization Error", "Failed to initialize data (corrupted?).", Unk_1409E52C0_Error{ nCode, true });
}
