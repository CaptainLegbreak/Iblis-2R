
## 2r-mkh0 (esk), 2026-12-16 19:00:52

Compatibility: documented original image via guarded runner;105 recovered pages excluded.

Best155B/33diff. Allocates256 bytes align8 through global allocator vtable, initializes padding bytes5..7/25..27 and zeroes176 bytes starting40, then initializes scalar fields and inline string (buffer50,capacity highbit|154), trailingF0/F8 zero. All155 bytes reached with proper virtual allocator reference and split zero-storage/string initialization. Original keeps buffer address inRCX and constant capacity inRAX, schedules pointer store after length; ours uses RAX buffer then replaces it with capacity, and stores pointer earlier. First residue+4E.7 compiles: initial all-member160B; corrected storage split155B49diff; capacity before terminator155B33diff; capacity before pointer155B48diff; C++17 and buffer-parameter helper unchanged33diff; flattened outer fields216B. Need genuine string constructor definition/source shape to settle scheduling. Retained clear33diff source; global type canonical void** cast to allocator interface at use.
