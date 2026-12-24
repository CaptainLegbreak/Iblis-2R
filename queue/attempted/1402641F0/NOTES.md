
## 2r-mkh0 (esk), 2026-12-19 01:40:31

# PATH_RayTrace source audit / six bounded probes

Complete primary PathMisc707 is positive source identity. Modern seven-input room/startX/startY/endX/endY/pattern/mask ABI is independently established by complete PATH_Knockback_Server; ONLY direct dependency is submitted ordinary collision2ABEC0. No protected metadata closure, no unknown dependency work. Actual native truncates both incoming int coordinates to uint16 before delta calculation; target coordinates are uint16 outputs. Every input retained; no flags/check modifications.

Six probes: literal body + standard abs, ushort formals801B; actual int formals with uint16 point construction779B; packed word point-copy operator779B inert; equivalent memcpy4 copy779B inert; selected volatile local current coordinate with scalar volatile-copy1012B; same packed-word volatile-copy986B. Native1037B. None exact. The plain779B structural source is int779.cpp. Selected volatile local model is explicitly NON-ORIGINAL (ordinary local memory publications across the same opaque collision calls); it is useful diagnostic evidence, not original-source claim. Best length1012 is volatile-scalar1012.cpp (restored candidate), but this is not merely25 differing bytes.

Native keeps two local packed points in incoming homes at frame+98/A0, writes current coordinate words before collision calls and copies whole packed current point into last afterward. Plain source compiler scalarizes these point locals into registers and shrinks frame50→40, explaining broad258-byte gap. Packed nonvolatile copy/memcpy did not inhibit scalarization. Volatile current-local model restores memory publications, but scalar copy reads each word separately, unlike native packed copy; packed volatile variant changes further scheduling and remains51 bytes short. No fabricated storage, fake uses, omitted args or changed collision behavior; no exact claim. Original/math source unchanged and all variants retained.

A supported modern Point/copy-lifetime source boundary may explain native memory dependence. Do not blindly replay generic RA or disable optimization/mitigations. No helper body parity claims made.
