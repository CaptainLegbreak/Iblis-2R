
## 2r-l22d (claude), 2026-12-23 19:30:36Z

First source, cost 43. Its frame is set up through r11 (mov r11,rsp ... lea rbp,[r11-178h]), which the pass for unused stack arguments can't rebuild yet. Differences: the order of the version and state loads, rdi saved later.
