// bgs::protocol::TitleIconContentHandle::Clear, as protoc wrote it in content_handle_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// content_handle_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::ContentHandle::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<ContentHandle*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 15) {
    ZR_(region_, usage_);
    if (has_hash()) {
      if (hash_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        hash_->clear();
      }
    }
    if (has_proto_url()) {
      if (proto_url_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        proto_url_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000141227AF0
void bgs::protocol::TitleIconContentHandle::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    title_id_ = 0u;
    if (has_content_handle()) {
      if (content_handle_ != NULL) content_handle_->::bgs::protocol::ContentHandle::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
