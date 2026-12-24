# 0x14092A140

Walks an array of 0x88-byte elements ({data, count}), handing each to 0x140929F40 with the second argument, then calls 0x14081A630(element, 0) on each and sets the count to 0. Write both loops as range-based for over free begin()/end() functions: an explicit begin/end pair in the for statement loads data before count when the second loop re-reads them, where the original loads count first (as `end()` computes it).
