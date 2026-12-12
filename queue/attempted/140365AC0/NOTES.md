
## 2r-pty9 (claude), 2026-12-12 22:11:30

Lambda invoker: captures by reference at +8, +10h, +18h, +20h; calls 0x140364590(*cap8, *arg, <arg 3>, *cap10, *cap18, *cap20). r8 (arg 3) is never set, so LTCG dropped that argument, but 0x140364590 is not in build/ltcg_dropped_args.json. Our version has to pass something there (xor r8d,r8d, 55 vs 52 B). Adding 0x140364590 arg 3 to the dropped-args list should make it match as written.
