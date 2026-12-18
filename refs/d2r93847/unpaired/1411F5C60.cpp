// Base64 (standard alphabet): forwards to the encoder 0x1411F5CC0 with the alphabet first. Written from the disassembly.

int sub_00000001411F5CC0(const char* szAlphabet, const void* pInput, unsigned long long nInputSize, char* pOutput, unsigned long long nOutputSize, unsigned long long* pWritten);   // 0x00000001411F5CC0

// 0x00000001411F5C60
int sub_00000001411F5C60(const void* pInput, unsigned long long nInputSize, char* pOutput, unsigned long long nOutputSize, unsigned long long* pWritten)
{
    return sub_00000001411F5CC0("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/", pInput, nInputSize, pOutput, nOutputSize, pWritten);
}
