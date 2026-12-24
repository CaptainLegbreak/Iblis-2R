# 0x1410B75B0

Builds a local event {int id from *pId, empty inline blz string} and passes it to slot 1 of a listener reached through a tagged reference (bit 0 set: pointer to the listener; clear: the listener is inline), then destroys the string (freed through 0x140B3AC60 when the capacity top bit is clear). First argument unused.

- The tag test must read the first byte (test byte ptr [r8],1), not the whole qword.
- The id must go in through the event constructor so its store comes before the string setup.
