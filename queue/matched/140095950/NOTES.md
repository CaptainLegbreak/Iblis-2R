# 0x140095950

std::optional-style reset of a held shared pointer (engaged flag after the value). Matched with the verified RefCount_0000000140847080 idiom from 0x140167830: uses decrement as ExchangeAdd(-1)==1, weaks as 'long n = ExchangeAdd(-1); if (n - 1 == 0)'. Plain _InterlockedDecrement on the weak count folds to cmp esi,1 and does not match.
