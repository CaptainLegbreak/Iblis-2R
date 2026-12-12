Import slot 0x1415DC390 named SetFilePointer. Evidence: 0x140B28AFD calls it with (handle, (int)pos, &(pos >> 32),
0 = FILE_BEGIN) and on -1 sets the cached position to -1; 0x140BC684C calls it with (handle, 0, NULL, 2 = FILE_END);
0x140B289F9 passes (handle, 0, &high, method) and turns a -1 result into a -1 position. Four arguments with a
low/high-pointer pair and INVALID_SET_FILE_POINTER (-1) is SetFilePointer.
