# 0x140085030

std::optional-style reset of a held shared pointer (engaged flag after the value). Matched with the verified RefCount_00000001407D5F40 idiom from 0x140139350: uses decrement as ExchangeAdd(-1)==1, weaks as 'long n = ExchangeAdd(-1); if (n - 1 == 0)'. Plain _InterlockedDecrement on the weak count folds to cmp esi,1 and does not match.
