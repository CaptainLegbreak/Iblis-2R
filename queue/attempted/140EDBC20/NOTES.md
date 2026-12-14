
## 2r-8hy5 (claude), 2026-12-14 03:36:16

# 0x140EDBC20 release notes

Home-slot family. The body matches byte for byte except the register save slot:
the original saves rbx at [rsp+0x10] and restores from [rsp+0x38]; our build uses
[rsp+8] / [rsp+0x30]. Everything else (store order, the 0xC0 reference release,
the four trailing count clears) is equal. candidate.cpp holds the matching body.
Same family as 140D5F910.
