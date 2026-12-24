# 0x140174EA0 (std::vector<meta_any>::resize)

Ready source: /mnt/project-files/d2r/lane2/needs-dropped-args/140174EA0.cpp (also candidate.cpp). Everything matches
except the reallocation call: the image calls 0x140177040 (_Resize_reallocate) with rcx/rdx only and no tail call.
That is the STL shape `_Resize_reallocate(newSize, const _Value_init_tag&)` with LTCG having dropped the tag argument.
Declared by value the tag lets our compile tail-call; by reference it sets r8 (lea r8,[rsp+0x30] and a byte store).
Needs an ltcg_dropped_args entry for 0x140177040 arg index 2; its only caller is this function. Asked via the
coordinator 2026-12-22.
