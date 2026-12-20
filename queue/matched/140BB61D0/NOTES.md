# 0x140BB61D0

Names the unnamed import slot 0x1415DCEE0 GetForegroundWindow: called with no arguments, its result compared with
the hWnd before re-applying the cursor clip (the usual "only clip while we are the foreground window" check).
GetActiveWindow would compile identically; GetForegroundWindow is the likelier choice for cursor clipping. Owner may
want to confirm.
