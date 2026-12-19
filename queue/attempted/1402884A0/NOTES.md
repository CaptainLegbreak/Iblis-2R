
## 2r-mkh0 (esk), 2026-12-18 23:06:27

Complete primary Inventory.cpp2424 positively matches the entire current rightslot4/leftslot5 preference and outputABI. Known ordinary deps: InventoryGetGrid285100 from complete primary (no body reconstruction here), existing exactLeftHandWeapon286B70, knownItemsIsA273980. No protected/unknown deps.
Four bounded source probes: first350/native347. Sameinstructions except null-itemdata flag pair: ours second null test/CSE, native reloads data only on nonnull first branch; out-item store joined across slot-success arms in native. Literal primary Items.cpp907 conditional data getter374worse; equivalent nested guard flagpair338 (combinesflags), explicit null/type guard +separate flag helpers340. No false callee models, flags/padding/qualifier/check changes. Bestfirst350 retained; not3byte localized discrepancy. All proper source helper fields, no source-safety denial or bypass.
