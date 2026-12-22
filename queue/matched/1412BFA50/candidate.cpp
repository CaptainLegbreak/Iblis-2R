// bgs::protocol::BGSMethodOptions::Clear, as protoc wrote it in method_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/method_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412BFA50
void bgs::protocol::BGSMethodOptions::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<BGSMethodOptions*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(id_, client_identity_routing_);
    ZR_(enable_fanout_, handle_destination_unreachable_);
    if (has_legacy_fanout_replacement()) {
      if (legacy_fanout_replacement_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        legacy_fanout_replacement_->clear();
      }
    }
    if (has_forward_key()) {
      if (forward_key_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        forward_key_->clear();
      }
    }
    if (has_custom_region_resolver()) {
      if (custom_region_resolver_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        custom_region_resolver_->clear();
      }
    }
  }
  if (_has_bits_[8 / 32] & 7936) {
    ZR_(explicit_region_routing_, obsolete_);
    client_register_type_ = 0;
    if (has_forward_key_proto_file()) {
      if (forward_key_proto_file_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        forward_key_proto_file_->clear();
      }
    }
    if (has_forward_shard_name()) {
      if (forward_shard_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        forward_shard_name_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
