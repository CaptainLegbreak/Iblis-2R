
## 2r-8hy5 (claude), 2026-12-21 00:09:15

# 14131ED70 parse bool from string view (2r-8hy5)
true for "true", "True" or "1" (g_141753AB8), via a string_view compare: memcmp(data, lit, min(len, n)) then
(int)(len - n). Original computes the min with branches (len > n -> n, else test len == 0); our compiler uses cmov
(203 vs 208 with ?: and with std::min). Splitting into two memcmp calls gives 322 bytes. Likely PGO branch vs cmov.
