
## 2r-l26c (claude), 2026-12-23 19:44:33Z

2r-l26c, Dec 23: equal but for r9 and r10 in the first loop: the image keeps the data tables in r10 and 0x21C in r9. The call to 0x14037BEE0 (unused second argument) sits in that loop, so it may match once a call can leave that argument out. The loop variable is shared by both loops, which stops the strength reduction.
