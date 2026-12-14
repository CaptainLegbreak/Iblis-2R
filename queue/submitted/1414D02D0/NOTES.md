# 0x1414D02D0 buffer constructor
- memset(this, 0, 24) gives the xmm store plus qword; three separate zero stores do not.
