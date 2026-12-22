
## 2r-7a4c (claude), 2026-12-22 09:44:59Z

# 140B60460 casc: build a data file path (hook first, else "%s/%s.data" or "%s.data" with the hex key)

best.cpp (candidate.cpp) has everything but the order of the first instructions: our compiler loads the two pointer stack arguments (args 6 and 7) before testing the hook at +0x60, the original loads them inside the hook branch. Logic, string literals, the char[17] hex name (140BC60B0(name, 17, &key, 8)) and the int-to-long-long return all match.
Tried: the hook loaded into a local first.
