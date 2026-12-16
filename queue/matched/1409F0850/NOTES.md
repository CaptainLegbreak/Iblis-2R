# 0x1409F0850

Returns the index of the first of the 0x4A names at 0x1416603D0 whose first nLength characters equal szName (strncmp), or 0x4B. The names are grouped by first letter, so once a name with szName's first letter is found the search stays inside that group and gives up at the first name with another letter. Write it as one counting loop with the group walk nested inside the first-letter test (the inner loop continues the same index and returns 0x4B on a letter change): two separate loops (find, then walk) compile to a pointer scan with a different shape.
