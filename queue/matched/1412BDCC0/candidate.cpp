// bgs::protocol::BGSServiceOptions::New, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BGSServiceOptions* BGSServiceOptions_default_instance_;   // 0x0000000141E10558
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::BGSServiceOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  descriptor_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  version_ = 0u;
  shard_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  resolve_client_instance_ = false;
  type_ = 0;
  api_type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  is_global_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::BGSServiceOptions::BGSServiceOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.BGSServiceOptions)
}

IBLIS_SHDTOR void bgs::protocol::BGSServiceOptions::SharedDtor() {
  if (descriptor_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete descriptor_name_;
  }
  if (shard_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete shard_name_;
  }
  if (api_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete api_type_;
  }
  if (this != BGSServiceOptions_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::BGSServiceOptions::~BGSServiceOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.BGSServiceOptions)
  SharedDtor();
}

// 0x00000001412BDCC0
bgs::protocol::BGSServiceOptions* bgs::protocol::BGSServiceOptions::New() const {
  return new BGSServiceOptions;
}
