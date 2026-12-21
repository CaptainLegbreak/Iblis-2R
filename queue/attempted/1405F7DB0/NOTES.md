
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:37:57Z

Copies the object's pair of weak references (+8 and +0x18, each copy promoted with the lock loop that leaves the
pointer null when the count is zero) and the int at +0x28 into a local, passes a third promoted copy of the first
reference by value plus a pointer to (second, value) to 0x1405F7010, then releases the local's two references with
0x14054B4E0.

best.cpp has the right frame and all three lock loops; what differs is the stretch between the second and third
copies: the original loads the first copy's two words before reading the int (into r8d), ours reads the int first
(into eax). Tried: nested or flat local struct.
