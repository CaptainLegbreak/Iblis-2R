
## 2r-lanes0709-esk (esk), 2026-12-16 23:24:24

Pet-info update baseline raw198, normalized184 same length asretail184, but relocation mismatch. All hot-body operations/loop are correct. Retail second unit-type assertion JNE at+18 is2B tosecondhalt+99. Our raw message LEAs enlarge secondhalt to+A0, forcing6B JNE, so call362190 shifts+37 ->+3B and loopalignment NOP consumes4B less; loop itself stillstarts+50. Dropping14B message setup alone does not relax JNE6->2 and repadloop by4, leaving wrong early offsets despite equal total184. Concrete branch-relaxation plus loop-realignment normalizer gap. No source steering; actualgetter paramsversion/records/index7 unchanged. One baseline compile sufficient.
