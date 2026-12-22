// Swaps two optional 0x404-byte blocks: both set swaps the values through a temporary, one set moves it across.
struct Block_14065AF40
{
    unsigned int aWords[0x101];
};

struct Optional_14065AF40
{
    Block_14065AF40 tValue;   // 0x000
    bool bHasValue;   // 0x404
};

// 0x000000014065AF40
void sub_000000014065AF40(Optional_14065AF40* pLeft, Optional_14065AF40* pRight)
{
    if (pLeft->bHasValue && pRight->bHasValue)
    {
        Block_14065AF40 tTemp = pLeft->tValue;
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
