struct Pair_14103F7C0
{
    float a[2];
    Pair_14103F7C0();
};

typedef Pair_14103F7C0 (*Getter_14103F7C0)(void* pSource);

// Calls the getter on the stored source and writes the result out.
// 0x000000014103F7C0
void sub_000000014103F7C0(void** ppSource, void* pUnused, Getter_14103F7C0 pfnGetter, Pair_14103F7C0* pOut)
{
    *pOut = pfnGetter(*ppSource);
}
