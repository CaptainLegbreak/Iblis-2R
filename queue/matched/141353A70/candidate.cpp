// Sets the value stored under the 64-bit key made of two 32-bit halves in the map at +0x110 (adding it if needed).

struct PairKeyedIntMap;

struct PairKeyedIntOwner
{
    char unk0x000[0x110];       // 0x000
    char aMap[0x10];            // 0x110 (PairKeyedIntMap)
};

struct Map_141357D10
{
    void** sub_0000000141357D10(const unsigned long long& nKeyRef);   // 0x0000000141357D10
};

// 0x0000000141353A70
void sub_0000000141353A70(PairKeyedIntOwner* pOwner, unsigned int nHigh, unsigned int nLow, int nValue)
{
    unsigned long long nKey = ((unsigned long long)nHigh << 32) | nLow;
    *((int*)((Map_141357D10*)((PairKeyedIntMap*)pOwner->aMap))->sub_0000000141357D10(*(const unsigned long long*)(&nKey))) = nValue;
}
