// bgs::protocol::SemanticVersion::Clear, as protoc wrote it in semantic_version.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/semantic_version.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412090C0
void bgs::protocol::SemanticVersion::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<SemanticVersion*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 15) {
    ZR_(major_version_, minor_version_);
    patch_version_ = 0u;
    if (has_version_string()) {
      if (version_string_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        version_string_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
