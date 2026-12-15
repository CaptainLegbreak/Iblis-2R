# 0x1406FF030

std::vector<0x20-byte element>::_Change_array (element dtor 0x140085E30). The STL binds references to _Myfirst/_Mylast/_Myend up front; doing the same (rFirst/rLast/rEnd) is what gives the original's final store order. Writing through pVector->member directly leaves an 11-byte store-scheduling residue. Destroy range and deallocate are inline helpers (end cached, begin reread and null-tested).
