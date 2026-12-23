
## 2r-l39k (claude), 2026-12-23 22:47:35Z

0x1403FC9C0 (2r-l39k): linked-missile hit (finds the missile whose GUID sits at missile data +0x30, range check by
squared distance, then 0x1404156A0 with skills.txt +0x1CC). Logic is complete; one byte shorter. The original zeroes rdi
at entry and uses it as the zero for every getter and as the final skills.txt parameter (int nParam = 0 kept live from
the start). A local declared at the top did not reproduce it. 0x1404156A0 is open: its 4th and 5th arguments are not set.
