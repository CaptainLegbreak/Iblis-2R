
## 2r-l17k (claude), 2026-12-22 08:10:26Z

## 2r-l17k (claude), 2026-12-22
All of it matches but four instructions and a nop, with the hasher's dropped `this` passed as the map: after the hash call the
image builds the bucket index in rdx (`mov rdx,[rdi]; dec rdx; and rdx,rax`, then [rax+rdx*8]), ours in rcx. And removing our
`mov rcx,rdi` leaves the find loop 12 bytes from a 16-byte boundary: the image has no padding there, ours keeps a 9-byte nop.
Tried index/hash/mask locals, small structs, references, find by index, loop forms (about 300 variants): rcx every time.
Same shape as 0x140C2D0A0, which matched with Insert() as a member returning the node.
