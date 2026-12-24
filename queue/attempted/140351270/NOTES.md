
## 2r-lanes0709-esk (esk), 2026-12-17 11:32:16

1 honest scratch baseline raw258/normalized251 vs247. Actual247 native tail39C240 omits first RCX setup after chance calls. Guarded COMPLETE directcallee39C240 read: entry stores incomingRCX to entryRSP8, but before reading that slot its mode normalization overwrites it; remaining body uses unitRDX/valueR8D and never incomingRCX. Thus potential dropped-first-formal LTCG setup gap; no new map or bogus ABI workaround. Other remaining4B may include frame/register roles, not claiming code-exact. Full faithful chance formula/playerconditional third,64-bit seed/mod100 andfallbackcall source retained.
