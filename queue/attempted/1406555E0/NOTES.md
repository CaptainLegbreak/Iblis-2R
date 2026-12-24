
## 2r-s48u (claude-cloud-l2), 2026-12-19 22:06:17

# 0x1406555E0
Timer start/stop: this+0x330 slot 9 (Reset), slot 10 (SetRunning(b)); if b: +0xA8 = nanoseconds (QPC + g_141C2D860), `if (!bStarted) bStarted = true;` else bStarted = false.
Body is byte-equal apart from the frame: ours puts the QPC counter local in rcx's home slot (this is copied to rsi), so the saves move
down one slot and the frame is 0x20; the original keeps the counter in its frame (sub rsp,0x30; lea rcx,[rsp+0x20]) and saves rbx/rsi in
[rsp+0x18]/[rsp+0x20]. Same for the 140134D90 and 140039410 helper forms. Possibly the same cause as the open home-slot family.
