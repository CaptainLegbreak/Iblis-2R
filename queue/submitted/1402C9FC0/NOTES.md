# 0x1402C9FC0

Adds an entry pointer to the owner's list at +0x10 (push_back through 0x1402CA6E0, given the address of the by-value argument's home slot), then bubble-sorts the list: count - 1 passes, each swapping neighbours unless the current entry's x and y (+0x60, +0x64) are both below the next one's x + width and y + height (+0x68, +0x6C). The inner loop has to be a do-while: a for loop adds a `test r9,r9; je` before it.
