
## 2r-cl07 (claude), 2026-12-22 19:30:12Z

# 0x140CAFE60 password panel: show or censor the pending game's password (391 B)

Logic complete; ours is 393 bytes. Pending game from 0x140C062C0 (+0x5162F0, engaged flag +0x120, password text +0x58/+0x60); "PasswordText" through the panel finder 0x140667550 cast to 0x140675C90's class; shown: set its text (+0x88, 0x140069E00), refresh (0x1406770C0), then "GamePasswordTooltip" through 0x140667600 cast to 0x140672D80's class gets the same text when the text widget's +0x1F7 flag is set; hidden: the localized "CensorGameNameAndPassword". Then the flag at +0x2A8.
Left: the original computes the pending pointer with `cmove` (null when not engaged) and branches on the same flag, keeping the pointer in r14 and bShow in r12; ours either drops the cmove (flag test first: 393 B) or keeps the flag alive and re-derives the pointer (ternary + null test: 446 B). Tried a pending getter, a flag local, unsigned char flag, if/assign form.
