// Packs two 32-bit halves into a 64-bit key and forwards it by address to the container at +0x110.
struct HashTable_14134A070;
int sub_000000014134A070(HashTable_14134A070* pTable, const unsigned long long* pKey);   // 0x000000014134A070

// 0x0000000141353AB0
void sub_0000000141353AB0(char* pThis, unsigned int nHigh, unsigned int nLow)
{
    unsigned long long nKey = ((unsigned long long)nHigh << 32) | nLow;
    sub_000000014134A070((HashTable_14134A070*)(pThis + 0x110), &nKey);
}
