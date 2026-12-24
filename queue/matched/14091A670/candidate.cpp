struct U64HashTable_1400DD330
{
    char pad00[0x18];
    float fScale;                           // 0x18
};

void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330

// Rounds the value divided by the object's scale to the nearest whole number and passes it on.
// 0x000000014091A670
void sub_000000014091A670(U64HashTable_1400DD330* pObject, unsigned long long nValue)
{
    sub_00000001400DD330(pObject, (unsigned long long)((float)nValue / pObject->fScale + 0.5f));
}
