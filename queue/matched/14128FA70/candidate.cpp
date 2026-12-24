// bgs::protocol::BGSFieldOptions::New, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BGSFieldOptions* BGSFieldOptions_default_instance_;   // 0x0000000141E103D8
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::BGSFieldOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  log_ = 1;
  shard_key_ = false;
  fanout_key_ = false;
  client_instance_key_ = false;
  realized_enum_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::BGSFieldOptions::BGSFieldOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.BGSFieldOptions)
}

IBLIS_SHDTOR void bgs::protocol::BGSFieldOptions::SharedDtor() {
  if (realized_enum_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete realized_enum_;
  }
  if (this != BGSFieldOptions_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::BGSFieldOptions::~BGSFieldOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.BGSFieldOptions)
  SharedDtor();
}

// 0x000000014128FA70
bgs::protocol::BGSFieldOptions* bgs::protocol::BGSFieldOptions::New() const {
  return new BGSFieldOptions;
}
