// bgs::protocol::EmbedInfo::mutable_provider, as protoc wrote it in embed_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_EmbedInfo_provider
#include "bgs/low/pb/client/embed_types.pb.h"
#include "bgs/low/pb/client/embed_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Provider* Provider_default_instance_;   // 0x0000000141D21278
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::Provider::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::Provider::Provider()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.Provider)
}

IBLIS_SHDTOR void bgs::protocol::Provider::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != Provider_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::Provider::~Provider() {
  // @@protoc_insertion_point(destructor:bgs.protocol.Provider)
  SharedDtor();
}

// 0x0000000141223300
::bgs::protocol::Provider* bgs::protocol::EmbedInfo::mutable_provider() {
  set_has_provider();
  if (provider_ == NULL) provider_ = new ::bgs::protocol::Provider;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.EmbedInfo.provider)
  return provider_;
}
