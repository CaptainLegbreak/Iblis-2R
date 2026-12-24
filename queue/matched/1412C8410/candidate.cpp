// Packs two 32-bit halves into a 64-bit key and forwards it by address to the container at +0x110.
struct HashTable_1412C3290;
int sub_00000001412C3290(HashTable_1412C3290* pTable, const unsigned long long* pKey);   // 0x00000001412C3290

// 0x00000001412C8410
void sub_00000001412C8410(char* pThis, unsigned int nHigh, unsigned int nLow)
{
    unsigned long long nKey = ((unsigned long long)nHigh << 32) | nLow;
    sub_00000001412C3290((HashTable_1412C3290*)(pThis + 0x110), &nKey);
}
