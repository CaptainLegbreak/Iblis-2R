# 0x140506A30

Vector swap-and-pop erase of a class element (begin +0x38, end +0x40): copy-construct a local from the last element, assign it into [nIndex], destroy the last, --end, then the local's destructor. One template covers 0x140506A30 (0x250 bytes), 0x140509A30 (0x290) and 0x14052FF60 (0x160); each callee is marked on its member declaration.
