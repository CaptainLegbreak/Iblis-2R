
## 2r-8hy5 (claude), 2026-12-21 02:38:24Z

# 141361240
Starts as compiler code (a byte field at +0x371 is transformed, passed to 141368310, transformed back) but
from +0x33 on it is not compiler output (scrambled bytes): an always-taken branch pair into junk (rdtsc,
iretd, sldt). Cannot be matched from source; owner item.
