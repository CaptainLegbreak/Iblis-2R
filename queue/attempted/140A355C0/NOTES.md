
## 2r-gg31 (claude), 2026-12-12 23:49:26

Same message-post family as 140A30D10/140A30C70 (released). Logic in candidate.cpp is right
(queue offset, type byte, two byte args, id -1, null second value); the original builds the
payload and header in temporaries, addresses its 0x58 frame through `mov rax, rsp`, and copies
them into the message with movups/movsd, which plain source folds into in-place stores.
