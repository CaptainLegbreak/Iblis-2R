// Base64 (URL-safe alphabet): forwards to the encoder 0x1411F5CC0 with the alphabet first. Written from the disassembly.

int sub_00000001411F5CC0(const char* szAlphabet, const void* pInput, unsigned long long nInputSize, char* pOutput, unsigned long long nOutputSize, unsigned long long* pWritten);   // 0x00000001411F5CC0

// 0x00000001411F5C90
int sub_00000001411F5C90(const void* pInput, unsigned long long nInputSize, char* pOutput, unsigned long long nOutputSize, unsigned long long* pWritten)
{
    return sub_00000001411F5CC0("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_", pInput, nInputSize, pOutput, nOutputSize, pWritten);
}
