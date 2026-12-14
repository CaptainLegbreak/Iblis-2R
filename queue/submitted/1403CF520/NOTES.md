# 0x1403CF520 hash lookup by 16-bit id
- Find takes a `long long` key (the call converts the short) and compares `(short)nKey`; this puts the movsx before the null test of the buckets like the original. A short parameter sinks the load past the test.
