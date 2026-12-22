// bgs::protocol::BGSServiceOptions::Clear, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412BDD60
void bgs::protocol::BGSServiceOptions::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<BGSServiceOptions*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 127) {
    ZR_(version_, type_);
    ZR_(resolve_client_instance_, is_global_);
    if (has_descriptor_name()) {
      if (descriptor_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        descriptor_name_->clear();
      }
    }
    if (has_shard_name()) {
      if (shard_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        shard_name_->clear();
      }
    }
    if (has_api_type()) {
      if (api_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        api_type_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
