// sljit's x86-64 emit_do_imm32: emits [REX] opcode imm32 into the compiler's buffer.
struct Compiler_1412E8730
{
    int nError;                             // 0x00
    char pad04[0x68 - 0x04];
    unsigned long long nSize;               // 0x68
};

unsigned char* sub_00000001412E8080(Compiler_1412E8730* pCompiler, unsigned long long nSize);   // 0x00000001412E8080

// 0x00000001412E8CF0
int sub_00000001412E8CF0(Compiler_1412E8730* pCompiler, unsigned char nRex, unsigned char nOpcode, long long nImm)
{
    unsigned long long nLength = (nRex ? 2 : 1) + sizeof(int);
    unsigned char* pInst = sub_00000001412E8080(pCompiler, 1 + nLength);
    if (!pInst)
        return pCompiler->nError;
    *pInst++ = (unsigned char)((nRex ? 2 : 1) + sizeof(int));
    pCompiler->nSize += nLength;
    if (nRex)
        *pInst++ = nRex;
    *pInst++ = nOpcode;
    *(int*)pInst = (int)nImm;
    return 0;
}
