// Passes whether the referenced value is non-zero to sub_000000014016E250.
void sub_000000014016E250(bool bValue);   // 0x000000014016E250

// 0x000000014016E530
void sub_000000014016E530(void* pUnused, const int* pValue)
{
    return sub_000000014016E250(*pValue != 0);
}
