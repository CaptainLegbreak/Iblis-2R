
## 2r-l14a (claude-cloud-l14), 2026-12-22 16:54:19Z

# 140409C70 (2r-l14a)
Everything is equal except the order of the three assert blocks at the end: the original has the type assert first, then the
null assert, then the record's; ours has null, record, type. That is block order from the profile, as in 1403EC520. With the
dropped assert messages removed and the jump written short, the sizes agree (192 bytes).
