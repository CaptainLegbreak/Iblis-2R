
## 2r-m14k (claude), 2026-12-22 10:42:46Z

9 bytes: only dil/sil and rsi/rdi are exchanged (the result flag wants sil, the declaration pointer and then the wanted
kind want rdi). The stride has to be read through a reference (or const unsigned int&) for the copy loop's order.
Tried: the flag as bool, int, unsigned char and by reference, early returns, the copy as an inline helper that returns
the flag, the kind passed by value, by reference and as the channel, automut depth 1 and random chains.
