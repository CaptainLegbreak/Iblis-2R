// iblis: eh:sc
// Frees the callable a holder owns.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Holder_140AA1C50
{
    Tagged14005F1C0* pTagged;               // 0x00
    bool bOwned;                            // 0x08
};

// 0x0000000140AA1C50
void sub_0000000140AA1C50(Holder_140AA1C50* pHolder) noexcept
{
    if (pHolder->bOwned)
        sub_000000014005EF70(pHolder->pTagged);
}
