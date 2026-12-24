// bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeRequest::New, as protoc wrote it in game_utilities_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/game_utilities_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace game_utilities {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetAllValuesForAttributeRequest* GetAllValuesForAttributeRequest_default_instance_;   // 0x0000000141E0FB58
}  // namespace client
}  // namespace v2
}  // namespace game_utilities
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeRequest::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  attribute_key_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeRequest::GetAllValuesForAttributeRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.game_utilities.v2.client.GetAllValuesForAttributeRequest)
}

IBLIS_SHDTOR void bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeRequest::SharedDtor() {
  if (attribute_key_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete attribute_key_;
  }
  if (this != GetAllValuesForAttributeRequest_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeRequest::~GetAllValuesForAttributeRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.game_utilities.v2.client.GetAllValuesForAttributeRequest)
  SharedDtor();
}

// 0x00000001411C4300
bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeRequest* bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeRequest::New() const {
  return new GetAllValuesForAttributeRequest;
}
