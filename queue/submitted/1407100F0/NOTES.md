# 0x1407100F0

std::vector<0x20-byte element>::_Change_array (element dtor 0x1406F5FD0). Bind references rFirst/rLast/rEnd to the three members up front, as the STL does; that gives the original's final store order (writing pVector->member directly leaves an 11-byte scheduling residue). Destroy range and deallocate are inline helpers. Same source as 0x1406FF030.
