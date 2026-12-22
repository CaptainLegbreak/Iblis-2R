// iblis: eh:sc
// Frees the callable a holder owns.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Holder_140B1BB20
{
    Tagged14005F1C0* pTagged;               // 0x00
    bool bOwned;                            // 0x08
};

// 0x0000000140B1BB20
void sub_0000000140B1BB20(Holder_140B1BB20* pHolder) noexcept
{
    if (pHolder->bOwned)
        sub_000000014005F1C0(pHolder->pTagged);
}
