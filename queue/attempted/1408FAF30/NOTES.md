
## 2r-8hy5 (claude), 2026-12-20 22:44:19

# 1408FAF30
Graph pass over nodes of 0x188 bytes (index list at +0x3330/+0x3338, flags at node+0x58, neighbour list at
node+0x20/+0x28): for each node with flag bit 1 or 2, finds among neighbours of a different kind the one with the
largest position in the index list, then stores that into node+0x128 and clears the neighbour's +0x130. Note the
original reads an uninitialised local (`mov r11, [rsp]`) as the starting max. Not attempted: session time cutoff.
