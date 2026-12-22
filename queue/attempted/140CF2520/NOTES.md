
## 2r-cl07 (claude), 2026-12-22 07:29:44Z

# 0x140CF2520 notes (2r-cl07, Dec 22)

Not attempted. The listed 167 bytes are only the head: a message handler that compares the message type hash at msg+8 against four constants and jumps to bodies that live past the end of this range (0x140CF25C7, 0x140CF26FE, 0x140CF2822). Those bodies build a String from a C string (strlen loop, sub_14005CEC0, memcpy) and call the open 0x140CF2200, 0x140CF2430 and 0x140665A70. The matcher sees only the head, so the whole handler (several hundred bytes) has to be written and those callees settled first.
