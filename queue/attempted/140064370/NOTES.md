
## 2r-7a4c (claude), 2026-12-22 18:37:05Z

# 0x140064370 notes

Program entry (WinMain-shaped; the 4th parameter's home slot is reused as argc): OpenSCManagerW(0,0,0xF003F) ->
OpenServiceW(name 0x1415FCB80, 0xF01FF); if the service exists, close both handles and run
StartServiceCtrlDispatcherW({name, ServiceMain 0x1400642B0},{0,0}), returning 0 on success. Otherwise (or on failure)
CommandLineToArgvW(GetCommandLineW(), &argc), convert with 0x140064140 (Argv result, hidden return), return 1 if null
or 0x140063EC0(argc, utf8 argv), free the block, LocalFree the wide argv.

Import slots worked out: 0x1415DC0B8 OpenSCManagerW, 0x1415DC098 OpenServiceW, 0x1415DC0C0 CloseServiceHandle,
0x1415DC0A0 StartServiceCtrlDispatcherW, 0x1415DCAD0 GetCommandLineW, 0x1415DCC70 CommandLineToArgvW.

best.cpp matches the service half except the table sits at +0x28 (original +0x30). The rest differs because the
original loads the converted pointer from the hidden-return slot once and keeps it in a register across the call to
0x140063EC0 (no reload, no second null test in the destructor): LTCG knew 0x140064140 does not keep the slot's
address. cl reloads it. Tried: null check before GetAllocator in the destructor, a move into a named local, releasing
the pointer before use. Callee 0x140063EC0 is still open.
