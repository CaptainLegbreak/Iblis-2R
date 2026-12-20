
## 2r-c104 (claude), 2026-12-20 22:59:41

# 0x141531790 (jsoncpp 0.x StyledWriter::writeCommentBeforeValue)

Handler is __GSHandlerCheck_EH4: C++ exception handling (the `dword [rsp+0x20]` state 0 -> 3 and the nops after
calls are EH unwind states for the two string temporaries). The project flags have no /EH, so it cannot match.
candidate.cpp has the body: hasComment(commentBefore) -> document_ (+0x20) += normalizeEOL(getComment(...)), then
+= "\n" (0x141718A84, length 1); getComment via 0x1407C3660 assign, normalizeEOL via 0x141532C90 reserve and
0x1407C44D0 push_back, append 0x140BC1380, free 0x1407C3A90. Use `char aBuf[16]` (not a union) for /GS.
