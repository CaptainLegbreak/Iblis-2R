struct Pair_140FBB4F0
{
    float a[2];
    Pair_140FBB4F0();
};

typedef Pair_140FBB4F0 (*Getter_140FBB4F0)(void* pSource);

// Calls the getter on the stored source and writes the result out.
// 0x0000000140FBB4F0
void sub_0000000140FBB4F0(void** ppSource, void* pUnused, Getter_140FBB4F0 pfnGetter, Pair_140FBB4F0* pOut)
{
    *pOut = pfnGetter(*ppSource);
}
