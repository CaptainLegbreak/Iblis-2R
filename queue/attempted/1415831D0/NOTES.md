
## 2r-ri6x (claude), 2026-12-12 22:13:23

A C runtime handler setter (encode with __security_cookie: ror by 64-(cookie&63), xor; returns the old one decoded). Original computes 64-(cookie&63) for the encode before the decode; ours schedules the decode first whatever the source order. Runtime code; should be marked middleware.
