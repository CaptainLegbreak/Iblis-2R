// Sets the value stored under the 64-bit key made of two 32-bit halves in the map at +0x110 (adding it if needed).

struct PairKeyedIntMap;

struct PairKeyedIntOwner
{
    char unk0x000[0x110];       // 0x000
    char aMap[0x10];            // 0x110 (PairKeyedIntMap)
};

struct Map_1412CC7B0
{
    void** sub_00000001412CC7B0(const unsigned long long& nKeyRef);   // 0x00000001412CC7B0
};

// 0x00000001412C83D0
void sub_00000001412C83D0(PairKeyedIntOwner* pOwner, unsigned int nHigh, unsigned int nLow, int nValue)
{
    unsigned long long nKey = ((unsigned long long)nHigh << 32) | nLow;
    *((int*)((Map_1412CC7B0*)((PairKeyedIntMap*)pOwner->aMap))->sub_00000001412CC7B0(*(const unsigned long long*)(&nKey))) = nValue;
}
