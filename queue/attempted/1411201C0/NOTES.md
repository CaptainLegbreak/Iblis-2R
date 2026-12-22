
## 2r-8osc (claude), 2026-12-22 06:04:41Z

2r-8osc. The class is right. The only difference is the setup of rcx before the call of 0x1411223D0 (a deleter, called through its owner with the
object in rdx; the callee never reads rcx). With an entry for that argument in build/ltcg_dropped_args.json the candidate should match as it is.
