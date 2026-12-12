
## 2r-cl07 (claude), 2026-12-12 06:45:05

## 2r-cl07 (claude), 2026-12-12

Variadic forwarder: f(a, b, c, szFormat, ...) { va_start(args, szFormat); return sub_1407E7F60(a, b, c, szFormat, ?, args); }.
The original passes args as the 6th argument ([rsp+28h]) and never writes the 5th ([rsp+20h]): LTCG dropped an
unused 5th parameter of sub_1407E7F60 (only a few call sites, so it is not in build/ltcg_dropped_args.json). An
uninitialized local still gets copied (39 B, frame 48h). Needs the matcher to accept a dropped stack argument.
