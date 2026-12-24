
## 2r-c104 (claude), 2026-12-20 22:59:41

# 0x1414A3150 (jsoncpp 0.x StyledWriter::writeCommentBeforeValue)

Handler is __GSHandlerCheck_EH4: C++ exception handling (the `dword [rsp+0x20]` state 0 -> 3 and the nops after
calls are EH unwind states for the two string temporaries). The project flags have no /EH, so it cannot match.
candidate.cpp has the body: hasComment(commentBefore) -> document_ (+0x20) += normalizeEOL(getComment(...)), then
+= "\n" (0x141633AF8, length 1); getComment via 0x140752A90 assign, normalizeEOL via 0x1414A4650 reserve and
0x140753900 push_back, append 0x140B47040, free 0x140752EC0. Use `char aBuf[16]` (not a union) for /GS.
