
## 2r-lanes0709-esk (esk), 2026-12-17 12:56:49

# 1402D2490
Three grounded probes: initial sibling2D22D0 source with actual object ID word gives177 vs174; passing observed ID through unused second slot gives178. Native second incoming formal of2D1180 is not independently used, but compiler declaration still generates setup; actual target retains ID inEDX for both word argument and dead slot. No fabricated helper body/clobber used. Baseline best177 retained by tool. Needs complete real2D1180 body or independently justified ABI/drop normalization before exact progress.
