// bgs::protocol::connection::v1::EchoRequest::New, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace connection {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static EchoRequest* EchoRequest_default_instance_;   // 0x0000000141E10290
}  // namespace v1
}  // namespace connection
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::connection::v1::EchoRequest::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  time_ = GOOGLE_ULONGLONG(0);
  network_only_ = false;
  payload_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  forward_ = NULL;
  forward_client_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::connection::v1::EchoRequest::EchoRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.connection.v1.EchoRequest)
}

// 0x0000000141277D50
bgs::protocol::connection::v1::EchoRequest* bgs::protocol::connection::v1::EchoRequest::New() const {
  return new EchoRequest;
}
