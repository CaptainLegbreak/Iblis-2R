// True while the flag 0x142A8D00F is set and 0x14009A5A0 finds something for the id 0x142A8D06C (type 1). Written
// from the disassembly.

extern bool g_0000000142A8D00F;   // 0x0000000142A8D00F
extern int g_0000000142A8D06C;   // 0x0000000142A8D06C
void* sub_000000014009A5A0(int nId, int nType);   // 0x000000014009A5A0

// 0x000000014016C490
bool sub_000000014016C490()
{
    return g_0000000142A8D00F && sub_000000014009A5A0(g_0000000142A8D06C, 1) != nullptr;
}
