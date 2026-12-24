// Swaps two optional 0x404-byte blocks: both set swaps the values through a temporary, one set moves it across.
struct Block_1405EB5F0
{
    unsigned int aWords[0x101];
};

struct Optional_1405EB5F0
{
    Block_1405EB5F0 tValue;   // 0x000
    bool bHasValue;   // 0x404
};

// 0x00000001405EB5F0
void sub_00000001405EB5F0(Optional_1405EB5F0* pLeft, Optional_1405EB5F0* pRight)
{
    if (pLeft->bHasValue && pRight->bHasValue)
    {
        Block_1405EB5F0 tTemp = pLeft->tValue;
        pLeft->tValue = pRight->tValue;
        pRight->tValue = tTemp;
    }
    else if (pLeft->bHasValue)
    {
        pRight->tValue = pLeft->tValue;
        pRight->bHasValue = true;
        pLeft->bHasValue = false;
    }
    else if (pRight->bHasValue)
    {
        pLeft->tValue = pRight->tValue;
        pLeft->bHasValue = true;
        pRight->bHasValue = false;
    }
}
