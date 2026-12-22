// bgs::protocol::profanity::v1::WordFilter::Clear, as protoc wrote it in profanity_filter_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/profanity_filter_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141283480
void bgs::protocol::profanity::v1::WordFilter::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_type()) {
      if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        type_->clear();
      }
    }
    if (has_regex()) {
      if (regex_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        regex_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
