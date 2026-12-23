struct U64HashTable_1400F9220
{
    char pad00[0x18];
    float fScale;                           // 0x18
};

void sub_00000001400F9220(U64HashTable_1400F9220* pMap, unsigned long long nRequested);   // 0x00000001400F9220

// Rounds the value divided by the object's scale to the nearest whole number and passes it on.
// 0x000000014098D230
void sub_000000014098D230(U64HashTable_1400F9220* pObject, unsigned long long nValue)
{
    sub_00000001400F9220(pObject, (unsigned long long)((float)nValue / pObject->fScale + 0.5f));
}
